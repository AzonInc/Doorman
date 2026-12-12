---
layout: orderpage
description: Order Management
footer: false
aside: false
sidebar: false
editLink: false
lastUpdated: false
---

<script setup lang="ts">
import type { DefaultTheme } from 'vitepress/theme'
import { VPButton } from 'vitepress/theme'

// Imported by hand: the automatic import of components does not reach the built pages
import ShopSettings from '../.vitepress/theme/components/ShopSettings.vue'
import OrderCard from '../.vitepress/theme/components/OrderCard.vue'
import LabelPrinter from '../.vitepress/theme/components/LabelPrinter.vue'
import OrderDialog from '../.vitepress/theme/components/OrderDialog.vue'

import { printerState } from '../.vitepress/theme/labelPrinter'
</script>

<script lang="ts">
import axios from 'axios'
// Cancelling and deleting get other names here: the template would call the imports in place of the methods below
import { advanceOrder, stepBackOrder, cancelOrder as cancelManagedOrder, deleteOrder as deleteManagedOrder, saveOrderNote, sendOrderMail, dismissMailProblem, resendOrderMail, changeOrderEmail, ORDER_STATUS, TODO_STATUS } from '../.vitepress/theme/orderAdmin'

import dayjs from 'dayjs';
import relativeTime from 'dayjs/plugin/relativeTime';
dayjs.extend(relativeTime);
dayjs.locale('en');

const api = axios.create({
   withCredentials: true,
   baseURL: 'https://order.doorman.azon.ai'
})

export default {
    data() {
        return {
            user: null,
            username: '',
            password: '',

            processing: false,


            product_data: null,

            orders: [],

            // 'todo', 'ongoing', 'all' or one status
            statusFilter: 'todo',
            orderFilter: '',

            currentPage: 1,
            ordersPerPage: 10,

            modalOpen: false,
            result_title: '',
            result_text: '',

            view: 'orders',
            notifyOpen: false,

            notifyStatus: 'pending_review',
            notifyTitle: 'Doorman',
            notifyMessageDE: '',
            notifyMessageEN: '',
        }
    },
    created() {
        api.get('/user', { 
            withCredentials: true 
        })
        .then(response => {
            this.user = response.data;

            if(this.user != null) {
                this.updateAvailability();
                this.loadOrders();
            }
        });
    },
    computed: {
        // The orders the search finds, whatever their status
        searchedOrders() {
            const text = this.orderFilter.toLowerCase().trim();
            if (!text) return this.orders;
            const fields = ['name', 'fullname', 'email', 'hash', 'message', 'discord', 'model', 'city', 'street', 'zip', 'address_extra'];
            return this.orders.filter(x => fields.some(f => String(x[f] ?? '').toLowerCase().includes(text)));
        },
        // The filters to choose from with the number of orders behind each of them. A status nothing is in is left out.
        statusFilters() {
            const found = this.searchedOrders;
            const filters = [
                { key: 'todo', label: 'To do' },
                { key: 'ongoing', label: 'Ongoing' },
                { key: 'mail', label: 'Mail not delivered' },
                ...Object.entries(ORDER_STATUS).map(([key, status]) => ({ key, label: status.label })),
                { key: 'all', label: 'All' },
            ].map(f => ({ ...f, count: found.filter(x => this.matchesStatus(x, f.key)).length }));
            return filters.filter(f => f.count > 0 || f.key === this.statusFilter || ['todo', 'ongoing', 'all'].includes(f.key));
        },
        filteredOrders() {
            return this.searchedOrders.filter(x => this.matchesStatus(x, this.statusFilter)).sort((a, b) => {
                const priorityA = this.statusPriority(a.status);
                const priorityB = this.statusPriority(b.status);

                if (priorityA !== priorityB) return priorityA - priorityB;

                if (a.status === 'reserved' || a.status === 'pending_shipment') {
                    // ascend
                    return a.id - b.id;
                } else if(a.status === 'shipped') {
                    // ascend
                    return a.updated_timestamp - b.updated_timestamp;
                } else {
                    // descend
                    return b.id - a.id;
                }
            });
        },
        paginatedOrders() {
            const start = (this.currentPage - 1) * this.ordersPerPage;
            const end = start + this.ordersPerPage;
            return this.filteredOrders.slice(start, end);
        },
        totalPages() {
            return Math.ceil(this.filteredOrders.length / this.ordersPerPage) || 1;
        },
        // Every order that is neither closed nor cancelled, the same as the filter "Ongoing"
        openOrderCount() {
            return this.orders.filter(x => this.matchesStatus(x, 'ongoing')).length;
        },
        openOrderItemCount() {
            return this.orders.filter(x => this.matchesStatus(x, 'ongoing')).reduce((sum, order) => sum + order.amount, 0);
        },
        // What has to be produced: per component what the open orders need, less what is in stock.
        // Orders that wait for payment or shipment took their parts from the stock already.
        production() {
            const need = (status) => {
                const sum = {};
                for (const order of this.orders.filter(x => x.status == status)) {
                    for (const [key, quantity] of Object.entries(order.product_details?.components || {})) {
                        sum[key] = (sum[key] || 0) + quantity * order.amount;
                    }
                }
                return sum;
            };
            const reserved = need('reserved');
            const fresh = need('pending_review');
            return (this.product_data?.components || []).map(c => {
                const ordered = (reserved[c.key] || 0) + (fresh[c.key] || 0);
                return { key: c.key, name: c.name, stock: c.stock, reserved: reserved[c.key] || 0, fresh: fresh[c.key] || 0, ordered, missing: Math.max(0, ordered - c.stock) };
            });
        },
        // Names of the components by key, for the order cards
        componentNames() {
            return Object.fromEntries((this.product_data?.components || []).map(c => [c.key, c.name]));
        },
        statusPriority(){
            return (status) => {
                if (status === 'pending_review') {
                    return 1;
                } else if (status === 'pending_shipment') {
                    return 2;
                } else if (status === 'pending_payment') {
                    return 3;
                } else if (status === 'reserved') {
                    return 4;
                } else if (status === 'shipped') {
                    return 5;
                } else if (status === 'closed') {
                    return 6;
                } else if (status === 'cancelled') {
                    return 7;
                } else {
                    return 8;
                }
            };
        },
    },
    watch: {
        user(user) {
            if (!user) {
                this.view = 'orders';
            }
        },
        orderFilter() {
            this.currentPage = 1;
        },
        statusFilter() {
            this.currentPage = 1;
        }
    },
    methods: {
        matchesStatus(order, filter) {
            if (filter === 'all') return true;
            if (filter === 'todo') return TODO_STATUS.includes(order.status);
            // Finished orders need no mail any more
            if (filter === 'mail') return !!order.mail_problem && !['closed', 'cancelled'].includes(order.status);
            if (filter === 'ongoing') return order.status != 'closed' && order.status != 'cancelled';
            return order.status === filter;
        },
        showModal(title, text) {
            this.modalOpen = true;
            this.result_title = title;
            this.result_text = text;
        },
        async updateUser(login = false) {
            api.get('/user', { 
                withCredentials: true 
            })
            .then(response => {
                this.user = response.data;
            });
        },
        async updateAvailability() {
            api.get('/products', { 
                withCredentials: true 
            })
            .then(response => {
                this.product_data = response.data;
            });
        },
        async loadOrders() {
            api.get('/order/list', { 
                withCredentials: true 
            })
            .then(response => {
                this.orders = response.data;
            })
            .catch(error => {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to load orders!'));
            });
        },
        async login() {
            api.post('/user/login', { username: this.username, password: this.password }, { 
                withCredentials: true 
            })
            .then(response => {
                if(response.data.success) {
                    this.updateUser(true);
                    this.updateAvailability();
                    this.loadOrders();
                } else {
                    this.showModal("Oops!", "Unknown error while logging in!");
                }
            })
            .catch(error => {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to login!'));
            });
        },
        async logout() {
            api.post('/user/logout', { 
                withCredentials: true 
            })
            .then(response => {
                this.updateUser();
                this.showModal("Bye!", "You successfully logged out.");
            })
            .catch(error => {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to logout!'));
            });
        },
        async sendNotification() {
            this.processing = true;
            api.post('/notify', { status: this.notifyStatus, title: this.notifyTitle, message_de: this.notifyMessageDE, message_en: this.notifyMessageEN }, { 
                withCredentials: true 
            })
            .then(response => {
                this.showModal("Sent!", "Notification sent successfully!");
                this.processing = false;
            })
            .catch(error => {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to send notification!'));
                this.processing = false;
            });
        },
        // Asks before something is done to an order, in a dialog that says what happens
        ask(question) {
            return this.$refs.dialog.ask(question);
        },
        // Runs one of the actions on an order and reloads the list when it was done
        async handleOrder(action, done, failed) {
            this.processing = true;
            try {
                if (await action()) {
                    this.updateAvailability();
                    this.loadOrders();
                    this.showModal(done[0], done[1]);
                }
            } catch (error) {
                console.log(error);
                this.showModal("Oops!", this.getErrorMessage(error, failed));
            } finally {
                this.processing = false;
            }
        },
        // Next step of an order. Confirming a payment prints the labels first.
        updateOrderStatus(order) {
            return this.handleOrder(() => advanceOrder(api, order, o => this.$refs.printer.printLabels(o), this.ask), ["Updated!", "The order status was updated successfully."], 'Failed to update order status!');
        },
        stepBack(order) {
            return this.handleOrder(() => stepBackOrder(api, order, this.ask), ["Moved back!", "The order is one step back, the customer was not notified."], 'Failed to move the order back!');
        },
        cancelOrder(order) {
            return this.handleOrder(() => cancelManagedOrder(api, order, this.ask), ["Cancelled!", "The order was cancelled successfully!"], 'Failed to cancel order!');
        },
        deleteOrder(order) {
            return this.handleOrder(() => deleteManagedOrder(api, order, this.ask), ["Deleted!", "The order was deleted successfully!"], 'Failed to delete order!');
        },
        // The note is stored right away, the list is not reloaded for it
        async saveNote(order, text) {
            try {
                order.note = await saveOrderNote(api, order, text);
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to save the note!'));
            }
        },
        // The form of the card closes when the order has the new mail
        async sendMail(order, subject, message) {
            this.processing = true;
            try {
                order.messages = await sendOrderMail(api, order, subject, message);
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to send the mail!'));
            } finally {
                this.processing = false;
            }
        },
        // Only the mail goes out again, the list is not reloaded for it
        async resendMail(order) {
            this.processing = true;
            try {
                if (await resendOrderMail(api, order, this.ask)) {
                    order.mail_problem = null;
                    this.showModal("Sent!", "The mail was sent again.");
                }
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to send the mail again!'));
            } finally {
                this.processing = false;
            }
        },
        async changeEmail(order) {
            try {
                const email = await changeOrderEmail(api, order, this.ask);
                if (email === false) return;
                order.email = email;
                order.mail_problem = null;
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to change the mail address!'));
            }
        },
        async dismissProblem(order) {
            try {
                await dismissMailProblem(api, order);
                order.mail_problem = null;
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to dismiss the mark!'));
            }
        },
        getErrorMessage(error, defaultMessage = "Something went wrong.") {
            if (!error) return defaultMessage;

            if (error.response) {
                return error.response.data?.error || error.response.data?.message || `Server error (${error.response.status})`;
            } else if (error.request) {
                return "No response from server. Please check your connection.";
            } else {
                return error.message || defaultMessage;
            }
        },
    }
}
</script>

<style>
.VPDoc .content {
    max-width: 1920px !important;
}
</style>

<style scoped>
/* Planning: what the open orders need of each component, one box each in the look of the order cards */
.production_parts {
    display: flex;
    flex-wrap: wrap;
    gap: 15px;
    margin-top: 14px;
    color: var(--vp-c-text-2);
}

.production_part {
    flex: 1 1 200px;
    min-width: 0;
    padding: 15px;
    border-radius: 12px;
    background-color: var(--vp-c-bg-soft);
}

.production_part > b {
    font-size: 14px;
    color: var(--vp-c-text-1);
}

.production_rows {
    display: flex;
    flex-direction: column;
    gap: 2px;
    margin-top: 4px;
    font-size: 14px;
}

.production_rows div {
    display: flex;
    justify-content: space-between;
    gap: 12px;
    line-height: 17px;
}

.production_rows span:last-child {
    font-weight: 500;
    color: var(--vp-c-text-1);
}

.production_rows .total.covered span:last-child {
    color: var(--vp-c-text-3);
}

.production_rows .total {
    margin-top: 6px;
    padding-top: 6px;
    border-top: 1px solid var(--vp-c-gray-3);
}

/* Filter of the order list: the search next to the title, below it one chip per status with its number of orders */
.order_filter {
    margin: 25px 0;
}

.order_filter_head {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    justify-content: space-between;
    gap: 12px 24px;
}

.order_filter_head h5 {
    margin: 0;
}

.order_count {
    padding: 0 8px;
    border-radius: 10px;
    background-color: var(--vp-c-default-soft);
    font-size: 12px;
    font-weight: 600;
    line-height: 20px;
    color: var(--vp-c-text-2);
}

.order_search {
    position: relative;
    flex: 1 1 260px;
    max-width: 420px;
}

.order_search input {
    margin: 0;
    padding-right: 36px;
}

.order_search_clear {
    position: absolute;
    top: 50%;
    right: 6px;
    width: 26px;
    height: 26px;
    transform: translateY(-50%);
    border-radius: 50%;
    font-size: 18px;
    line-height: 1;
    color: var(--vp-c-text-2);
}

.order_search_clear:hover {
    background-color: var(--vp-c-default-soft);
    color: var(--vp-c-text-1);
}

.order_chips {
    display: flex;
    flex-wrap: wrap;
    gap: 8px;
    margin-top: 14px;
}

.order_chip {
    display: inline-flex;
    flex: none;
    align-items: center;
    gap: 8px;
    padding: 0 12px;
    border: 1px solid transparent;
    border-radius: 16px;
    background-color: var(--vp-c-bg-soft);
    font-size: 13px;
    font-weight: 500;
    line-height: 30px;
    white-space: nowrap;
    color: var(--vp-c-text-2);
    transition: color 0.25s, border-color 0.25s, background-color 0.25s;
}

.order_chip span {
    font-size: 12px;
    font-variant-numeric: tabular-nums;
    color: var(--vp-c-text-3);
}

.order_chip:hover {
    border-color: var(--vp-c-brand-1);
    color: var(--vp-c-text-1);
}

.order_chip.active {
    border-color: var(--vp-button-brand-bg);
    background-color: var(--vp-button-brand-bg);
    color: var(--vp-button-brand-text);
}

.order_chip.active span {
    color: inherit;
    opacity: 0.8;
}

/* Phone: the search takes the row, the chips stay in one line that is swiped sideways */
@media (max-width: 640px) {
    .order_search {
        flex-basis: 100%;
        max-width: none;
    }

    .order_chips {
        flex-wrap: nowrap;
        margin-right: -24px;
        padding-right: 24px;
        overflow-x: auto;
        scrollbar-width: none;
    }

    .order_chips::-webkit-scrollbar {
        display: none;
    }
}

textarea,input,select {
    background-color: var(--vp-c-bg);
    width: 100%;
    font-size: 14px;
    border-radius: 8px;
    border: 1px solid var(--vp-c-divider);
    padding: 10px 12px;
    transition: color .25s,border-color .25s,background-color .25s;
    height: 40px;
    font-family: inherit;
}

textarea:hover,input:hover,select:hover {
    border: 1px solid var(--vp-button-brand-active-bg);
    transition: color .1s,border-color .1s,background-color .1s
}

textarea {
    height: 100px
}

.page-actions {
    display: flex;
    gap: 10px;
    flex-wrap: wrap;
    justify-content: flex-end;
}

.settings-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
    margin-top: 25px;
}

.settings-page-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    flex-wrap: wrap;
    gap: 10px;
}

.settings-page-header h5 {
    margin: 0 0 5px;
}

.settings-page-header div div {
    color: var(--vp-c-text-2);
    font-size: 14px;
}

.order_list {
    display: flex;
    flex-direction: column;
    gap: 15px;
}

.switch {
    position: relative;
    display: inline-block;
    width: 42px;
    height: 24px;
    flex-shrink: 0;
}

.switch input {
    opacity: 0;
    width: 0;
    height: 0;
}

.switch .slider {
    position: absolute;
    inset: 0;
    background-color: var(--vp-c-gray-3);
    transition: .2s;
    border-radius: 24px;
    cursor: pointer;
}

.switch .slider:before {
    position: absolute;
    content: "";
    height: 18px;
    width: 18px;
    left: 3px;
    bottom: 3px;
    background-color: white;
    transition: .2s;
    border-radius: 50%;
}

.switch input:checked + .slider {
    background-color: var(--vp-button-brand-bg);
}

.switch input:checked + .slider:before {
    transform: translateX(18px);
}

.switch input:disabled + .slider {
    opacity: 0.5;
    cursor: not-allowed;
}
</style>

<ContactModal :show="notifyOpen" @close="notifyOpen = false">
    <template #header>
        <h3>Customer Notification</h3>
    </template>
    <template #body>
      <div>
        <div style="
            margin-bottom: 15px;
            display: flex;
            justify-content: space-between;
            align-items: center;
            flex-wrap: wrap;
            gap: 15px 0;
        ">
            <div style="flex: 1 0 60%; min-width: 250px;">
                <h5 class="firmware_title_row" style="margin-bottom: 5px;margin-top: 0;">Notify</h5>
                <div>Send notification to customers.</div>
            </div>
            <div style="
                flex: 0 0 40%;
                min-width: 250px;
                display: flex;
                justify-content: space-between;
                align-items: center;
                gap: 15px;
                flex-grow: 1;
            ">
                <input type="text" id="notify_status" v-model="notifyStatus" />
                <VPButton type="button" text="Send" :disabled="!notifyMessageDE || !notifyMessageEN || processing" @click="sendNotification" />
            </div>
        </div>
        <div style="display: flex; flex-direction: column; gap: 10px;">
            <label for="notifyTitle">Subject</label>
            <input type="text" id="notifyTitle" name="notifyTitle" v-model="notifyTitle" placeholder="Doorman" />
        </div>
        <div style="display: flex; flex-direction: column; gap: 10px;">
            <label for="notifyMessageDE">German Message</label>
            <textarea id="notifyMessageDE" name="notifyMessageDE" v-model="notifyMessageDE" placeholder="Message"></textarea>
        </div>
        <div style="display: flex; flex-direction: column; gap: 10px;">
            <label for="notifyMessageEN">English Message</label>
            <textarea id="notifyMessageEN" name="notifyMessageEN" v-model="notifyMessageEN" placeholder="Message"></textarea>
        </div>
      </div>
    </template>
</ContactModal>

<ContactModal :show="modalOpen" @close="modalOpen = false">
    <template #header>
        <h3>{{ result_title }}</h3>
    </template>
    <template #body>
        {{ result_text }}
    </template>
</ContactModal>

<div style="display: flex;justify-content: space-between;align-items:center;">
    <h1 class="firmware_title_row" style="margin-bottom: 10px;margin-top: 10px;">Order Management <Badge v-if="printerState.connected" type="tip" text="Printer connected" style="cursor: pointer;" title="Label printer" @click="$refs.printer?.show()" /></h1>
    <div v-if="user" class="page-actions">
        <VPButton theme="alt" type="button" :text="view === 'settings' ? '‹ Orders' : '⚙️'" :title="view === 'settings' ? 'Back to the orders' : 'Settings'" :aria-label="view === 'settings' ? 'Back to the orders' : 'Settings'" @click="view = view === 'settings' ? 'orders' : 'settings'" />
        <VPButton theme="alt" type="button" text="Logout" @click="logout" />
    </div>
</div>
<div style="margin-bottom: 25px;">
    <div v-if="user">
        <span>There {{ openOrderCount == 1 ? 'is' : 'are' }} currently <b>{{ openOrderCount }}</b> open {{ openOrderCount == 1 ? 'order' : 'orders' }} containing <b>{{ openOrderItemCount }}</b> {{ openOrderItemCount == 1 ? 'item' : 'items' }}.</span>
        <div class="production_parts">
                <div v-for="part in production" :key="part.key" class="production_part">
                    <b>{{ part.name }}</b>
                    <div class="production_rows">
                        <div title="In orders that are reserved and wait for stock"><span>Reserved</span><span>{{ part.reserved }}</span></div>
                        <div title="In new requests that are not reviewed yet"><span>New requests</span><span>{{ part.fresh }}</span></div>
                        <div><span>In stock</span><span>{{ part.stock }}</span></div>
                        <div class="total" :class="{ covered: part.missing == 0 }"><span><b>To produce</b></span><span><b>{{ part.missing }}</b></span></div>
                    </div>
                </div>
        </div>
    </div>
    <span v-else>Welcome to the Order Management Service! Please login to manage the orders.</span>
</div>
<hr>

<div v-if="!user">
    <h5 class="firmware_title_row" style="margin-bottom: 10px;margin-top: 10px;">Login</h5>
    <div style="display: flex; gap: 15px;justify-content: space-between;align-items:center;">
        <input type="text" name="username" id="username" v-model="username" placeholder="Username" />
        <input type="password" name="password" id="password" v-model="password" placeholder="Password" />
        <VPButton type="button" text="Login" @click="login" />
    </div>
</div>
<div v-else>
<div v-if="view === 'settings'" class="settings-page">
    <div class="settings-page-header">
        <div>
            <h5 class="firmware_title_row">Settings</h5>
            <div>Products, stock, shipping, payment and the announcement of the shop.</div>
        </div>
        <VPButton theme="alt" type="button" @click="notifyOpen = true" text="Send Notification" />
    </div>
    <ShopSettings @changed="updateAvailability" />
</div>
<div v-show="view === 'orders'">
    <LabelPrinter ref="printer" @error="showModal" />
    <OrderDialog ref="dialog" />
    <div class="order_filter">
        <div class="order_filter_head">
            <h5 class="firmware_title_row">Orders <span class="order_count">{{ filteredOrders.length }}</span></h5>
            <div class="order_search">
                <input type="text" name="orderFilter" id="orderFilter" placeholder="Search name, mail, request number, city ..." aria-label="Search orders" v-model="orderFilter" />
                <button v-if="orderFilter" type="button" class="order_search_clear" title="Clear search" aria-label="Clear search" @click="orderFilter = ''">&times;</button>
            </div>
        </div>
        <div class="order_chips">
            <button v-for="filter in statusFilters" :key="filter.key" type="button" class="order_chip" :class="{ active: statusFilter === filter.key }" :aria-pressed="statusFilter === filter.key" @click="statusFilter = filter.key">{{ filter.label }}<span>{{ filter.count }}</span></button>
        </div>
    </div>
    <div v-if="orders.length > 0" class="order_list">
        <div v-if="orders.length > 0 && filteredOrders.length == 0" class="danger custom-block">
            <p class="custom-block-title">SORRY</p>
            <p>No order matches your filter!<template v-if="searchedOrders.length > 0 && statusFilter !== 'all'">{{ ' ' }}<a href="#" @click.prevent="statusFilter = 'all'">Show the {{ searchedOrders.length }} {{ searchedOrders.length === 1 ? 'match' : 'matches' }} in all orders</a></template></p>
        </div>
        <OrderCard v-for="order in paginatedOrders" :key="order.id" collapsible :order="order" :component-names="componentNames" :processing="processing" @next="updateOrderStatus(order)" @back="stepBack(order)" @cancel="cancelOrder(order)" @delete="deleteOrder(order)" @note="saveNote(order, $event)" @mail="(subject, message) => sendMail(order, subject, message)" @dismiss-problem="dismissProblem(order)" @resend="resendMail(order)" @email="changeEmail(order)" />
        <div style="display: flex; justify-content: space-between; align-items: center; gap: 10px; margin-top: 20px;">
            <div style="display: flex; align-items: center; gap: 10px;">
                Show:
                <select style="width: 70px;" name="ordersPerPage" class="form-control" id="ordersPerPage" v-model="ordersPerPage">
                    <option value="10">10</option>
                    <option value="20">20</option>
                    <option value="50">50</option>
                    <option value="100">100</option>
                </select>
            </div>
            <div style="display: flex; align-items: center; gap: 10px;">
                <VPButton 
                    theme="alt" 
                    type="button" 
                    text="‹" 
                    :disabled="currentPage === 1"
                    @click="currentPage--"
                />
                <span>Page {{ currentPage }} of {{ totalPages }}</span>
                <VPButton 
                    theme="alt" 
                    type="button" 
                    text="›" 
                    :disabled="currentPage === totalPages"
                    @click="currentPage++"
                />
            </div>
        </div>
    </div>
    <div v-else class="info custom-block">
        <p class="custom-block-title">SORRY</p>
        <p>No order available!</p>
    </div>
</div>
</div>