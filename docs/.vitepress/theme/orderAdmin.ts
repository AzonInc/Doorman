// What the order management and the order page share when an order is handled while logged in.
import type { AxiosInstance } from 'axios'

// next: the button that moves an order on from this status, effect: what that does
export const ORDER_STATUS: Record<string, { label: string, color: 'info' | 'tip' | 'warning' | 'danger', next: string, effect: string }> = {
    pending_review: { label: 'New', color: 'warning', next: 'Reserve', effect: 'The order is accepted and waits for stock. The customer gets a mail that a unit is reserved.' },
    reserved: { label: 'Reserved', color: 'warning', next: 'Request payment', effect: 'The stock is taken for this order and the customer gets the payment instructions by mail. Without enough stock nothing happens.' },
    pending_payment: { label: 'Pending payment', color: 'warning', next: 'Confirm payment', effect: 'The labels are printed and the customer gets a mail that the payment arrived.' },
    pending_shipment: { label: 'Pending shipment', color: 'danger', next: 'Mark as shipped', effect: 'The customer gets a mail that the order is on its way.' },
    shipped: { label: 'Waiting for arrival', color: 'danger', next: 'Mark as received', effect: 'The order is closed and the customer gets a last mail.' },
    closed: { label: 'Closed', color: 'tip', next: '', effect: '' },
    cancelled: { label: 'Cancelled', color: 'info', next: '', effect: '' },
}

// The orders that wait for the management, not for stock, the customer or the post
export const TODO_STATUS = ['pending_review', 'pending_shipment']

// The status a step back leads to. A cancelled order cannot be brought back.
const PREVIOUS_STATUS: Record<string, string> = {
    reserved: 'pending_review',
    pending_payment: 'reserved',
    pending_shipment: 'pending_payment',
    shipped: 'pending_shipment',
    closed: 'shipped',
}

export function orderStatus(status: string) {
    return ORDER_STATUS[status] || { label: 'Unknown', color: 'info', next: '', effect: '' }
}

export function previousStatus(status: string) {
    return PREVIOUS_STATUS[status] || ''
}

// A question to the management before something is done to an order
export interface OrderQuestion {
    title: string
    text: string
    // Label of the button that goes ahead
    confirm: string
    // Something that cannot be taken back
    danger?: boolean
    // A text that has to be entered to go ahead
    input?: { label: string, placeholder?: string, value?: string }
}

// Answers false when the question was dismissed, otherwise the entered text ('' without input)
export type Ask = (question: OrderQuestion) => Promise<string | false>

const post = (api: AxiosInstance, order: any, action: string, body: object = {}) =>
    api.post('/order/' + order.id + '/' + action, body, { withCredentials: true })

// Moves an order one step on. Confirming a payment prints the labels first; printLabels answers
// false when the printer still has to be connected, then nothing is changed.
// Answers whether the order was moved. Throws when printing or the service fails.
export async function advanceOrder(api: AxiosInstance, order: any, printLabels: (order: any) => Promise<boolean>, ask: Ask) {
    const state = orderStatus(order.status)
    if (!state.next) return false

    const needsTracking = order.shipping_method == 'tracking' && order.status == 'pending_shipment'
    const answer = await ask({
        title: state.next + '?',
        text: state.effect,
        confirm: state.next,
        input: needsTracking ? { label: 'Tracking ID', placeholder: 'The number of the shipment' } : undefined,
    })
    if (answer === false) return false

    if (order.status == 'pending_payment') {
        if (!await printLabels(order)) return false
    }

    await post(api, order, 'next', { tracking: answer })
    return true
}

// Takes the last step of an order back. Answers whether it was moved.
export async function stepBackOrder(api: AxiosInstance, order: any, ask: Ask) {
    const previous = previousStatus(order.status)
    if (!previous) return false

    const stock = order.status == 'pending_payment' ? ' The stock taken for it is given back.' : ''
    const answer = await ask({
        title: 'Take a step back?',
        text: 'The order goes back from "' + orderStatus(order.status).label + '" to "' + orderStatus(previous).label + '".' + stock + ' The customer gets no mail about it.',
        confirm: 'Back to ' + orderStatus(previous).label,
    })
    if (answer === false) return false

    await post(api, order, 'previous')
    return true
}

export async function cancelOrder(api: AxiosInstance, order: any, ask: Ask) {
    const stock = ['pending_payment', 'pending_shipment'].includes(order.status) ? ' Its stock goes to the next reserved orders.' : ''
    const answer = await ask({
        title: 'Cancel this order?',
        text: 'The customer gets a mail that the order was cancelled.' + stock + ' A cancelled order cannot be brought back.',
        confirm: 'Cancel the order',
        danger: true,
    })
    if (answer === false) return false

    await post(api, order, 'cancel')
    return true
}

export async function deleteOrder(api: AxiosInstance, order: any, ask: Ask) {
    const answer = await ask({
        title: 'Delete this order?',
        text: 'The order of ' + (order.fullname || order.name) + ' and its note are removed for good. The customer gets no mail.',
        confirm: 'Delete the order',
        danger: true,
    })
    if (answer === false) return false

    await post(api, order, 'delete')
    return true
}

// Why a mail to the customer did not arrive, as the service reports it with an order
export function mailProblemText(problem: { kind: string } | null | undefined) {
    if (!problem) return ''
    if (problem.kind == 'address') return 'The mail address does not exist.'
    if (problem.kind == 'domain') return 'The mail server of the address was not found, the part after the @ is probably misspelled.'
    if (problem.kind == 'send') return 'The mail could not be sent.'
    return 'The mail server of the customer refused the mail.'
}

// Sends a text of the management to the customer, answers the mails written for the order so far
export async function sendOrderMail(api: AxiosInstance, order: any, subject: string, message: string): Promise<any[]> {
    const { data } = await post(api, order, 'mail', { subject, message })
    return data.messages
}

// The mail an order in this status got last, '' when there is none to send again
const STATUS_MAIL: Record<string, string> = {
    pending_review: 'the confirmation of the request',
    reserved: 'the mail that a unit is reserved',
    pending_payment: 'the payment instructions',
    pending_shipment: 'the mail that the payment arrived',
    shipped: 'the mail that the order is on its way',
    closed: 'the mail that the order is complete',
}

export function canResendMail(order: any) {
    return !!order.email && !!STATUS_MAIL[order.status]
}

// Sends the mail of the current status once more, nothing else changes. Answers whether it was sent.
export async function resendOrderMail(api: AxiosInstance, order: any, ask: Ask) {
    const answer = await ask({
        title: 'Send the mail again?',
        text: order.email + ' gets ' + STATUS_MAIL[order.status] + ' once more. Nothing else changes about the order.',
        confirm: 'Send again',
    })
    if (answer === false) return false

    await post(api, order, 'resend')
    return true
}

// Corrects the mail address of an order, no mail is sent. Answers the stored address, or false.
export async function changeOrderEmail(api: AxiosInstance, order: any, ask: Ask): Promise<string | false> {
    const answer = await ask({
        title: 'Correct the mail address',
        text: 'Only the address is changed, no mail is sent. Use "Send mail again" afterwards if the customer should get the last mail.',
        confirm: 'Save address',
        input: { label: 'Mail address', value: order.email },
    })
    if (answer === false) return false

    const { data } = await api.put('/order/' + order.id + '/email', { email: answer }, { withCredentials: true })
    return data.email
}

// Takes the mark of a mail that did not arrive from an order
export async function dismissMailProblem(api: AxiosInstance, order: any) {
    await api.delete('/order/' + order.id + '/mail-problem', { withCredentials: true })
}

// Stores the note of the management on an order, answers the note as it was stored
export async function saveOrderNote(api: AxiosInstance, order: any, note: string): Promise<string> {
    const { data } = await api.put('/order/' + order.id + '/note', { note }, { withCredentials: true })
    return data.note
}
