// Label printer (Niimbot) for the order pages: one connection for the whole site,
// the labels of an order and the printing itself.
import { reactive } from 'vue'
import QRCode from 'qrcode'
import {
    Utils,
    RequestCommandId,
    ResponseCommandId,
    NiimbotBluetoothClient,
    NiimbotSerialClient,
    ImageEncoder,
} from '@mmote/niimbluelib'
import { labelLogo } from './labelLogo'

export type LabelType = 'standard_sender' | 'standard_receiver' | 'quickstart'

export const LABEL_WIDTH = 384
export const LABEL_HEIGHT = 240

// error: last failure of the connection itself, shown by the printer dialog
export const printerState = reactive({ connected: false, connecting: false, error: '' })

let client: any = null

function markConnected() {
    if (!printerState.connected) {
        printerState.connecting = false
        printerState.connected = true
    }
}

export async function connectPrinter(transport: 'ble' | 'serial') {
    if (client) {
        client.disconnect()
    }

    client = transport === 'ble' ? new NiimbotBluetoothClient() : new NiimbotSerialClient()
    const current = client

    current.on('packetsent', (e: any) => {
        console.log(`>> ${Utils.bufToHex(e.packet.toBytes())} (${RequestCommandId[e.packet.command]})`)
    })

    current.on('packetreceived', (e: any) => {
        console.log(`<< ${Utils.bufToHex(e.packet.toBytes())} (${ResponseCommandId[e.packet.command]})`)
        markConnected()
    })

    current.on('heartbeat', markConnected)

    current.on('heartbeatfailed', (res: any) => {
        if (res.failedAttempts >= 3) {
            if (!printerState.connected) {
                printerState.error = 'Connection to label printer could not be established!'
            }
            current.disconnect()
        }
    })

    current.on('disconnect', () => {
        if (client !== current) return
        printerState.connecting = false
        printerState.connected = false
    })

    current.on('printprogress', (e: any) => {
        console.log(`Page ${e.page}/${e.pagesTotal}, Page print ${e.pagePrintProgress}%, Page feed ${e.pageFeedProgress}%`)
    })

    printerState.error = ''
    printerState.connecting = true
    try {
        await current.connect()
    } catch (e) {
        printerState.connecting = false
        throw e
    }
}

export function disconnectPrinter() {
    const current = client
    client = null
    if (current) {
        current.disconnect()
    }
    printerState.connecting = false
    printerState.connected = false
}

// Which labels an order gets when its payment is confirmed
export function labelsFor(order: any): LabelType[] {
    if (order.shipping_method == 'envelope' && order.shipping_region == 'DE') {
        return ['standard_sender', 'standard_receiver']
    }
    return ['quickstart']
}

// Prints what is on the canvas. Throws when the printer reports a problem.
export async function printCanvas(canvas: HTMLCanvasElement) {
    if (!client || !printerState.connected) {
        throw new Error('The label printer is not connected.')
    }

    const quantity = 1
    const encoded = ImageEncoder.encodeCanvas(canvas, 'top')
    const printTaskName = client.getPrintTaskType() ?? 'B1'

    const printTask = client.abstraction.newPrintTask(printTaskName, {
        totalPages: quantity,
        statusPollIntervalMs: 100,
        statusTimeoutMs: 8_000,
        labelType: 1 // WithGaps
    })

    try {
        await printTask.printInit()
        await printTask.printPage(encoded, quantity)
        await printTask.waitForFinished()
    } finally {
        await printTask.printEnd()
    }
}

function loadImage(src: string): Promise<HTMLImageElement> {
    return new Promise((resolve, reject) => {
        const img = new Image()
        img.onload = () => resolve(img)
        img.onerror = reject
        img.src = src
    })
}

function drawWrappedText(ctx: CanvasRenderingContext2D, text: string, font: string, smallFont: string, x: number, y: number, lineHeight: number, offset: number, divider: string, maxWidth: number) {
    ctx.font = font
    const words = text.split(' ')
    let line = ''
    const lines: string[] = []

    // Precompute wrapping
    for (let n = 0; n < words.length; n++) {
        const testLine = line + words[n] + ' '
        const testWidth = ctx.measureText(testLine).width
        if (testWidth > maxWidth && n > 0) {
            lines.push(line.trim())
            line = words[n] + ' '
        } else {
            line = testLine
        }
    }
    lines.push(line.trim())

    // Wrapped to several lines: use the smaller font
    const isWrapped = lines.length > 1
    if (isWrapped) {
        ctx.font = smallFont
    }

    y = y + offset

    lines.forEach((l, i) => {
        if (i < lines.length - 1) {
            ctx.fillText(isWrapped ? (l + divider) : l, x, y)
            // Smaller spacing between wrapped lines
            y += isWrapped ? lineHeight - 10 : lineHeight
        } else {
            ctx.fillText(l, x, y)
        }
    })

    // After the last line always the normal spacing
    y += lineHeight

    return y
}

// Draws one label of an order on the canvas
export async function drawLabel(canvas: HTMLCanvasElement, order: any, type: LabelType) {
    const ctx = canvas.getContext('2d')!
    ctx.fillStyle = 'white'
    ctx.fillRect(0, 0, canvas.width, canvas.height)

    ctx.fillStyle = 'black'
    ctx.textBaseline = 'top'

    const x = 5
    let y = 10
    const lineHeight = 40
    const maxWidth = canvas.width - x * 2
    const normalFont = '32px Inter'
    const smallFont = '28px Inter'
    const german = order.language == 'de'
    const firstName = String(order.fullname || '').split(' ')[0]

    const drawQRCodeAndLogo = async () => {
        const size = 90
        const qrUrl = await QRCode.toDataURL(
            `https://order.doorman.azon.ai/order/${order.hash}`,
            { margin: 1, width: size }
        )

        try {
            const [qrImg, logoImg] = await Promise.all([loadImage(qrUrl), loadImage(labelLogo)])
            ctx.drawImage(qrImg, 295, 10, size, size)
            ctx.drawImage(logoImg, 5, 145, 90, 90)
        } catch (err) {
            console.error('Image load failed', err)
        }

        ctx.font = '19px monospace'
        ctx.fillText(order.hash, 298, 105)
        drawWrappedText(
            ctx,
            german ? 'Scanne den QR Code für die Schnellstart Anleitung' : 'Scan the QR Code to open the Quickstart Guide',
            '20px Inter', '20px Inter', 110, 170, lineHeight, 0, '', 260
        )
    }

    if (type === 'standard_sender') {
        ctx.font = normalFont
        ctx.fillText('Florian Heß', x, y)
        y += lineHeight
        ctx.fillText('Petrinistr. 19', x, y)
        y += lineHeight
        ctx.fillText('97080 Würzburg', x, y)
        await drawQRCodeAndLogo()
    } else if (type === 'quickstart') {
        if (german) {
            y = drawWrappedText(ctx, 'Vielen Dank', normalFont, normalFont, x, y, lineHeight, 0, '', 260)
            drawWrappedText(ctx, `dass du Doorman unterstützt, ${firstName}.`, '20px Inter', '20px Inter', x, y, lineHeight, 0, '', 270)
        } else {
            y = drawWrappedText(ctx, 'Thank you', normalFont, normalFont, x, y, lineHeight, 0, '', 260)
            drawWrappedText(ctx, `for supporting the Doorman project, ${firstName}.`, '20px Inter', '20px Inter', x, y, lineHeight, 0, '', 270)
        }
        await drawQRCodeAndLogo()
    } else if (type === 'standard_receiver') {
        y = drawWrappedText(ctx, order.name, smallFont, smallFont, x, y, lineHeight, 0, '-', maxWidth)
        if (order.address_extra) {
            y = drawWrappedText(ctx, order.address_extra, smallFont, smallFont, x, y, lineHeight, 0, '-', maxWidth)
        }
        y = drawWrappedText(ctx, order.street, smallFont, smallFont, x, y, lineHeight, 0, '-', maxWidth)
        drawWrappedText(ctx, `${order.zip} ${order.city}`, smallFont, smallFont, x, y, lineHeight, 0, '', maxWidth)
    }
}
