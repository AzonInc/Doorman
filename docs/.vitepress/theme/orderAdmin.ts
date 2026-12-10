// What the order management and the order page share when an order is handled while logged in.
import type { AxiosInstance } from 'axios'

export const ORDER_STATUS: Record<string, { label: string, color: 'info' | 'tip' | 'warning' | 'danger', next: string }> = {
    pending_review: { label: 'New', color: 'warning', next: 'Reserve' },
    reserved: { label: 'Reserved', color: 'warning', next: 'Request payment' },
    pending_payment: { label: 'Pending payment', color: 'warning', next: 'Confirm payment' },
    pending_shipment: { label: 'Pending shipment', color: 'danger', next: 'Mark as shipped' },
    shipped: { label: 'Waiting for arrival', color: 'danger', next: 'Mark as received' },
    closed: { label: 'Closed', color: 'tip', next: '' },
    cancelled: { label: 'Cancelled', color: 'info', next: '' },
}

export function orderStatus(status: string) {
    return ORDER_STATUS[status] || { label: 'Unknown', color: 'info', next: '' }
}

// Moves an order one step on. Confirming a payment prints the labels first; printLabels answers
// false when the printer still has to be connected, then nothing is changed.
// Answers whether the order was moved. Throws when printing or the service fails.
export async function advanceOrder(api: AxiosInstance, order: any, printLabels: (order: any) => Promise<boolean>) {
    const next = orderStatus(order.status).next
    if (!next) return false
    if (!confirm(next + ' - continue?')) return false

    if (order.status == 'pending_payment') {
        if (!await printLabels(order)) return false
    }

    let tracking = ''
    if (order.shipping_method == 'tracking' && order.status == 'pending_shipment') {
        tracking = prompt('Provide the Tracking ID:') || ''
        if (!tracking) return false
    }

    await api.post('/order/' + order.id + '/next', { tracking }, { withCredentials: true })
    return true
}
