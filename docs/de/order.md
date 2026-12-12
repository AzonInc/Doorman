---
layout: orderpage
description: Hol dir deinen Doorman S3, bereit für nahtlose Einrichtung und Nutzung.
editLink: false
lastUpdated: false
---

<script setup lang="ts">
import type { DefaultTheme } from 'vitepress/theme'
import { VPButton } from 'vitepress/theme'

// Imported by hand: the automatic import of components does not reach the built pages
import OrderCard from '../.vitepress/theme/components/OrderCard.vue'
import LabelPrinter from '../.vitepress/theme/components/LabelPrinter.vue'
import OrderDialog from '../.vitepress/theme/components/OrderDialog.vue'

import dayjs from 'dayjs';
import relativeTime from 'dayjs/plugin/relativeTime';
dayjs.extend(relativeTime);

import 'dayjs/locale/de';
dayjs.locale('de');

import IconFluentEmojiRocket from '~icons/fluent-emoji/rocket'
import IconNotoPackage from '~icons/noto/package'
import IconTwemojiFlagGermany from '~icons/twemoji/flag-germany'
import IconTwemojiFlagSwitzerland from '~icons/twemoji/flag-switzerland';
import IconTwemojiFlagEuropeanUnion from '~icons/twemoji/flag-european-union'
import EmojioneV1GlobeShowingAmericas from '~icons/emojione-v1/globe-showing-americas';
import IconLogosPaypal from '~icons/logos/paypal';
import IconSimpleIconsSepa from '~icons/simple-icons/sepa';
import IconMdiPackageVariantClosed from '~icons/mdi/package-variant-closed';
import IconMdiTruckOutline from '~icons/mdi/truck-outline';
import IconMdiHomeOutline from '~icons/mdi/home-outline';
import IconMdiAccountOutline from '~icons/mdi/account-outline';
import IconMdiCreditCardOutline from '~icons/mdi/credit-card-outline';
import IconMdiClipboardCheckOutline from '~icons/mdi/clipboard-check-outline';
import IconMdiChevronLeft from '~icons/mdi/chevron-left';
import IconMdiChevronRight from '~icons/mdi/chevron-right';
import MingcuteTimeFill from '~icons/mingcute/time-fill';
import IonMail from '~icons/ion/mail';
import IcBaselineDiscord from '~icons/ic/baseline-discord';
import PhCpuBold from '~icons/ph/cpu-bold';
import PepiconsPopHash from '~icons/pepicons-pop/hash';
import IconMdiUpdate from '~icons/mdi/update';
</script>

<script lang="ts">
import axios from 'axios'
import { advanceOrder, stepBackOrder, cancelOrder, deleteOrder, saveOrderNote, sendOrderMail, dismissMailProblem, resendOrderMail, changeOrderEmail } from '../.vitepress/theme/orderAdmin'

const api = axios.create({
   withCredentials: true,
   baseURL: 'https://order.doorman.azon.ai'
})

const allCountries = [
    { value: 'AT', label: 'Österreich' },
    { value: 'BE', label: 'Belgien' },
    { value: 'BG', label: 'Bulgarien' },
    { value: 'HR', label: 'Kroatien' },
    { value: 'CY', label: 'Zypern' },
    { value: 'CZ', label: 'Tschechische Republik' },
    { value: 'DK', label: 'Dänemark' },
    { value: 'EE', label: 'Estland' },
    { value: 'FI', label: 'Finland' },
    { value: 'FR', label: 'Frankreich' },
    { value: 'DE', label: 'Deutschland' },
    { value: 'GR', label: 'Griechenland' },
    { value: 'HU', label: 'Ungarn' },
    { value: 'IE', label: 'Irland' },
    { value: 'IT', label: 'Italien' },
    { value: 'LV', label: 'Lettland' },
    { value: 'LT', label: 'Litauen' },
    { value: 'LU', label: 'Luxemburg' },
    { value: 'MT', label: 'Malta' },
    { value: 'NL', label: 'Niederlande' },
    { value: 'PL', label: 'Polen' },
    { value: 'PT', label: 'Portugal' },
    { value: 'RO', label: 'Rumänien' },
    { value: 'SK', label: 'Slovakei' },
    { value: 'SI', label: 'Slovenien' },
    { value: 'SE', label: 'Schweden' },
    { value: 'ES', label: 'Spanien' },
    { value: 'CH', label: 'Schweiz' },
    { value: 'RS', label: 'Serbien' },
    { value: 'CN', label: 'China' },
    { value: 'IS', label: 'Island' },
];

export default {
    data() {
        const envelopeTrackingDetails = 'Diese Option ähnelt Päckchen, ist jedoch für kleinere Bestellmengen gedacht.';
        const parcelTrackingDetails = 'Wähle diese Option, wenn du auf Sendungsverfolgung verzichten kannst. Verlorene Sendungen können nicht erstattet oder ersetzt werden.';
        const packageTrackingDetails = 'Empfohlen für eine zuverlässige Lieferung mit <u>Sendungsverfolgung</u>. Verlorene Sendungen können untersucht oder reklamiert werden.';

        return {
            errors: {
                fullname: false,
                name: false,
                email: false,
                street: false,
                zip: false,
                city: false,
                country: false,
                model: false,
            },
            user: null,
            status: {},
            orderHash: '',
            copied: '',
            processing: false,
            form: {
                language: 'de',
                fullname: '',
                name: '',
                email: '',
                discord: '',
                street: '',
                zip: '',
                city: '',
                country: 'DE',
                address_extra: '',
                product: 'core_board',
                amount: 1,
                shipping_region: 'DE',
                shipping_method: 'envelope',
                payment_option: 'paypal',
                message: '',
                model: ''
            },
            max_items: 4,
            // Parts of the Doorman S3 that can be put together to a kit, every combination is one of the products
            kit_parts: [
                { key: 'core_board', details: 'Der Doorman S3 selbst: das Gateway zwischen deiner Sprechanlage und deinem Smart Home.' },
                { key: 'audio_extension', details: 'Zusatzplatine für die Audio-Funktionen. Benötigt Core Board Revision 2.0.0 oder neuer.' },
                { key: 'enclosure', details: 'Schützt die Platinen - für sichtbare Montage und Aufputz.' },
            ],
            last_kit: '',
            // Unterstützte Systeme. Auswahl und Modell werden als ein Text gesendet.
            intercom_systems: [
                { key: 'tc_bus', name: 'TC:BUS', details: 'TCS, Koch, Niko, Scantron, ältere Jung', examples: 'TCS ISH3030, TCS ISW3030, Koch TTS25' },
                { key: 'scs_bus', name: 'SCS:BUS', details: 'BTicino, Legrand, Tegui', examples: 'BTicino Classe 100, BTicino Sprint L2' },
                { key: 'siedle_in_home', name: 'Siedle Bus', details: 'z.B. BTS 850-02, AIB 150-01', examples: 'BTS 850-02, AIB 150-01' },
                { key: 'siedle_1n', name: 'Siedle 1+n', details: 'z.B. HTS 711-01, HTS 811-0', examples: 'HTS 711-01, HTS 811-0' },
                { key: 'siedle_6n', name: 'Siedle 6+n', details: 'z.B. HT 611-01, HT 411-02', examples: 'HT 611-01, HT 411-02' },
                { key: 'other', name: 'Anderes', details: 'Andere Marke oder unsicher', examples: '' },
            ],
            model_system: 'tc_bus',
            model_name: '',
            // Names of countries the management added, by country code
            country_names: {},
            payment_options: [
                {
                    key: 'paypal',
                    name: 'PayPal',
                    icon: IconLogosPaypal,
                    details: 'Bitte wähle bei PayPal <code>Freunde & Familie</code>, um zusätzliche Gebühren zu vermeiden. Wenn du eine andere Option nutzt, musst du die Gebühren selbst tragen.',
                },
                {
                    key: 'sepa',
                    name: 'SEPA-Überweisung',
                    icon: IconSimpleIconsSepa,
                    details: 'Wenn PayPal für dich nicht geeignet ist (z. B. wegen Gebühren), kannst du auch per SEPA-Überweisung bezahlen.',
                },
            ],
            products: [
                {
                    key: 'core_board',
                    components: { core_board: 1 },
                    name: 'Core Board',
                    image: '/base-board.png',
                    details: 'Core Board only. For mounting inside a wall box or indoor station enclosure.',
                    info: '<p>Das Core Board ist der Doorman S3 selbst: ein Gateway für deine Gegensprechanlage auf Basis des ESP32-S3, mit Bus-Schaltung, Spannungsversorgung und Relais.</p><p>Du schließt es an die Schraubklemmen deiner Innenstation an. Es funktioniert mit <b>TC:BUS</b> Anlagen (TCS, Koch, umgelabelte Niko, Scantron und ältere Jung Modelle) und je nach Revision mit weiteren Systemen wie dem Siedle In-Home-Bus.</p><p>Wähle es, wenn deine Innenstation keinen Smart Slot hat oder du das Relais, die Schraubklemmen oder die Audio Extension brauchst.</p><p>Welche Revision welche Systeme unterstützt, steht in der <a href="/de/reference/core-board#revisionen">Core Board Referenz</a>.</p>',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'audio_extension',
                    components: { audio_extension: 1 },
                    name: 'Audio Extension',
                    image: '/audio-extension.png',
                    details: 'Audio Extension only - upgrade your Doorman.<br><i>*Requires Core Board revision 2.0.0 or newer.</i>',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'enclosure',
                    components: { enclosure: 1 },
                    name: 'Protective Enclosure',
                    image: '/enclosure-only.png',
                    details: 'The Enclosure for everything - perfect for visible installations. Replacement or spare.',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'core_board_enclosure',
                    components: { core_board: 1, enclosure: 1 },
                    name: 'Starter Pack',
                    image: '/enclosure-base-board.png',
                    details: 'Core Board and Enclosure. Ideal for visible and surface-mounted installations in your home.',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'core_board_audio_extension',
                    components: { core_board: 1, audio_extension: 1 },
                    name: 'Audio Essentials Pack',
                    image: '/base-board-audio-extension.png',
                    details: 'Core Board and Audio Extension. For mounting inside a wall box or indoor station enclosure.',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'core_board_audio_extension_enclosure',
                    components: { core_board: 1, audio_extension: 1, enclosure: 1 },
                    name: 'All inclusive Pack',
                    image: '/enclosure-audio-extension.png',
                    details: 'Core Board, Audio Extension, and Enclosure. This is everything you will ever need.',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                },
                {
                    key: 'doorman_ffi',
                    components: { doorman_ffi: 1 },
                    systems: ['tc_bus', 'other'],
                    name: 'Doorman FFI',
                    image: '/doorman-ffi.png',
                    details: 'Steck-Gateway für den Smart Slot von TCS TASTA und SENSO, Koch 60 und 70 Innenstationen.',
                    info: '<p>Doorman FFI ist ein kompaktes Steck-Gateway mit ESP32. Es wird direkt in den Smart Slot der Innenstation gesteckt und von ihr versorgt, eine Verkabelung an den Bus-Klemmen ist nicht nötig.</p><p>Es passt nur in Innenstationen der <b>TCS TASTA</b> und <b>SENSO</b> Serie sowie der <b>Koch 60</b> und <b>70</b> Serie.</p><p>Es hat kein Relais und keine Schraubklemmen und lässt sich nicht mit der Audio Extension oder dem Gehäuse kombinieren. Für alle anderen Innenstationen nimm das Core Board.</p>',
                    price: 0,
                    available: false,
                    available_units: 0,
                    available_timestamp: 0
                }
            ],
            shipping_regions: [
                {
                    key: 'DE',
                    name: 'Deutschland',
                    details: 'Doorman kommt aus Deutschland- daher gibt es hier die günstigsten Versandoptionen.',
                    icon: IconTwemojiFlagGermany,
                    options: [
                        {
                            key: 'envelope',
                            name: 'Großbrief',
                            icon: '',
                            details: envelopeTrackingDetails,
                            price: 0,
                            max_items: 0
                        },
                        {
                            key: 'standard',
                            name: 'Päckchen',
                            icon: '',
                            details: parcelTrackingDetails,
                            price: 0,
                            max_items: 0
                        },
                        {
                            key: 'tracking',
                            name: 'Paket',
                            icon: '',
                            details: packageTrackingDetails,
                            price: 0,
                            max_items: 0
                        }
                    ],
                    countries: [
                        'DE'
                    ],
                    defaultCountry: 'DE'
                },
                {
                    key: 'CH',
                    name: 'Schweiz',
                    details: 'Bitte beachte, dass der Zoll gelegentlich zu leichten Verzögerungen führen kann.',
                    icon: IconTwemojiFlagSwitzerland,
                    options: [
                        {
                            key: 'standard',
                            name: 'Päckchen',
                            icon: '',
                            details: parcelTrackingDetails,
                            price: 0,
                            max_items: 0
                        },
                        {
                            key: 'tracking',
                            name: 'Paket',
                            icon: '',
                            details: packageTrackingDetails,
                            price: 0,
                            max_items: 0
                        }
                    ],
                    countries: [
                        'CH'
                    ],
                    defaultCountry: 'CH'
                },
                {
                    key: 'EU',
                    name: 'Europäische Union',
                    details: 'Die Lieferzeiten können je nach Land leicht variieren.',
                    icon: IconTwemojiFlagEuropeanUnion,
                    options: [
                        {
                            key: 'standard',
                            name: 'Päckchen',
                            icon: '',
                            details: parcelTrackingDetails,
                            price: 0,
                            max_items: 0
                        },
                        {
                            key: 'tracking',
                            name: 'Paket',
                            icon: '',
                            details: packageTrackingDetails,
                            price: 0,
                            max_items: 0
                        }
                    ],
                    countries: [
                        'AT','BE','BG','HR','CY','CZ','DK','EE','FI','FR','GR','HU','IE','IT','LV','LT','LU','MT','NL','PL','PT','RO','SK','SI','SE','ES'
                    ],
                    defaultCountry: 'AT'
                },
                {
                    key: 'INT',
                    name: 'Irgendwo anders',
                    details: 'Wenn dein Land nicht in der Liste ist, helfe ich Dir gerne – schreib mir einfach eine Mail.',
                    icon: EmojioneV1GlobeShowingAmericas,
                    options: [
                        {
                            key: 'standard',
                            name: 'Päckchen',
                            icon: '',
                            details: parcelTrackingDetails,
                            price: 0,
                            max_items: 0
                        },
                        {
                            key: 'tracking',
                            name: 'Paket',
                            icon: '',
                            details: packageTrackingDetails,
                            price: 0,
                            max_items: 0
                        }
                    ],
                    countries: [
                        'RS','CN','IS'
                    ],
                    defaultCountry: 'RS'
                }
            ],
            steps: ['system', 'product', 'shipping', 'address', 'contact', 'payment', 'summary'],
            step_index: 0,
            max_step: 0,
            step_labels: {"system": "System", "product": "Produkt", "shipping": "Versand", "address": "Adresse", "contact": "Kontakt", "payment": "Zahlung", "summary": "Absenden"},
            step_titles: {"system": "Welche Sprechanlage hast du?", "product": "Was brauchst du?", "shipping": "Wohin soll's geschickt werden?", "address": "Deine Lieferadresse", "contact": "Wie kann ich dich erreichen?", "payment": "Wie willst du bezahlen?", "summary": "Fast geschafft!"},
            step_descriptions: {"system": "Wähle dein System und gib das Modell deiner Innenstation ein.", "product": "Wähle deinen Doorman und was dabei sein soll.", "shipping": "Wähle das Ziel und wie dein Doorman verschickt werden soll.", "address": "Hierhin wird dein Doorman geschickt.", "contact": "Darüber bekommst du Updates zu deiner Anfrage. Benachrichtigungen werden automatisch versendet, schau also auch in deinen Spam-Ordner.", "payment": "Bezahlt wird noch nicht. Sobald deine Anfrage geprüft und dein Doorman verfügbar ist, bekommst du eine E-Mail mit der Zahlungsaufforderung.", "summary": "Prüfe deine Angaben und sende deine unverbindliche Anfrage ab."},
            summary_labels: {"product": "Paket", "model": "Innenstation", "shipping": "Versand", "address": "Adresse", "contact": "Kontakt", "payment": "Zahlung"},
            modalOpen: false,
            result_title: '',
            result_text: '',
            infoOpen: false,
            info_title: '',
            info_html: '',
            availability_extra_text: ''
        }
    },
    created() {
        api.get('/order', { 
            withCredentials: true 
        })
        .then(res => {
            this.status = res.data;
        })
        .catch(() => {
            this.status = { status: 'error' };
        });

        api.get('/user', { 
            withCredentials: true 
        })
        .then(response => {
            this.user = response.data;
        })
        .catch(() => {
            this.user = null;
        });

        this.fetchProductData();
    },
    watch: {
        'form.shipping_region'(newRegion, oldRegion) {
            const destination = this.shipping_regions.find(d => d.key === newRegion);
            if (!destination) return;
            this.form.country = destination.countries.includes(destination.defaultCountry) ? destination.defaultCountry : destination.countries[0];
            const shipping_option = destination.options.find(d => d.key === this.form.shipping_method);
            if (!shipping_option) {
                this.form.shipping_method = destination.options.some(o => o.key === 'standard') ? 'standard' : destination.options[0]?.key;
            }
        },
        'form.name'(val) {
            this.errors.name = !val;
        },
        'form.fullname'(val) {
            this.errors.fullname = !val;
        },
        'form.email'(val) {
            // Simple email regex validation
            const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
            this.errors.email = !emailRegex.test(val);
        },
        'form.street'(val) {
            this.errors.street = !val;
        },
        'form.zip'(val) {
            this.errors.zip = !val;
        },
        'form.city'(val) {
            this.errors.city = !val;
        },
        'form.country'(val) {
            this.errors.country = !val;
        },
        'form.model'(val) {
            this.errors.model = !val;
        },
        model_system() {
            this.updateModel();
            // A product that does not fit the new system gives way to the first one that does
            const fitting = this.compatible_products;
            if (!fitting.some(p => p.key === this.form.product)) {
                this.form.product = (fitting.find(p => p.available) || fitting[0])?.key || this.form.product;
            }
        },
        model_name() {
            this.updateModel();
        },
        'form.amount'(newAmount, oldAmount) {
            const shipping_region = this.shipping_regions.find(d => d.key === this.form.shipping_region);
            const shipping_option = shipping_region.options.find(d => d.key === this.form.shipping_method);
            if (!shipping_option) return;

            if (shipping_option.max_items != 0 && newAmount > shipping_option.max_items) {
                const fits = shipping_region.options.filter(o => o.max_items == 0 || newAmount <= o.max_items);
                this.form.shipping_method = (fits.find(o => o.key === 'standard') || fits[0] || shipping_option).key;
            }
        },
    },
    computed: {
        // Products that could work with the chosen intercom system
        compatible_products() {
            return this.products.filter(p => !p.systems || p.systems.includes(this.model_system));
        },
        // Products that consist of kit parts only, and the ones that stand for themselves
        kit_products() {
            const parts = this.kit_parts.map(p => p.key);
            return this.compatible_products.filter(p => {
                const keys = Object.keys(p.components || {});
                return keys.length > 0 && keys.every(k => parts.includes(k));
            });
        },
        standalone_products() {
            return this.compatible_products.filter(p => !this.kit_products.includes(p));
        },
        kit_selected() {
            return this.kit_products.some(p => p.key === this.form.product);
        },
        // The kit that is put together, or the one a click on the Doorman S3 leads back to
        kit_choice() {
            const kits = this.kit_products;
            if (this.kit_selected) return this.current_product;
            return kits.find(p => p.key === this.last_kit && p.available) || kits.find(p => p.available) || kits[0];
        },
        current_product() {
            return this.products.find(p => p.key === this.form.product);
        },
        // The parts to choose from, with what a click on each of them leads to
        visible_parts() {
            const current = this.current_product;
            const selected = Object.keys(current?.components || {});
            const keys = this.kit_selected
                ? this.kit_parts.map(p => p.key).filter(k => this.kit_products.some(p => p.components[k]))
                : selected;
            return keys.map(key => {
                const meta = this.kit_parts.find(p => p.key === key) || {};
                const single = this.singleProduct(key) || {};
                const isSelected = selected.includes(key);
                const target = this.kit_selected ? this.kitAfterToggle(key) : null;
                let price = '';
                if (!isSelected && target && target.price > 0) {
                    const adds = selected.every(c => target.components[c]);
                    price = adds ? '+ ' + (target.price - current.price).toFixed(2) + ' €' : target.price.toFixed(2) + ' €';
                }
                return {
                    key,
                    name: single.name || key,
                    image: single.image,
                    info: single.info,
                    details: meta.details || single.details || '',
                    selected: isSelected,
                    disabled: !target || !target.available,
                    target,
                    price,
                    hint: !isSelected && target && !target.available ? (this.productAvailabilityText(target) || 'Aktuell nicht verfügbar.') : ''
                };
            });
        },
        // What the kit costs less than its parts one by one
        kit_saving() {
            const current = this.current_product;
            const keys = Object.keys(current?.components || {});
            if (!current || keys.length < 2 || !(current.price > 0)) return 0;
            const single = keys.reduce((sum, key) => sum + (this.singleProduct(key)?.price || 0) * current.components[key], 0);
            return Math.max(0, single - current.price);
        },
        // What the looked up request consists of, component by component
        status_components() {
            const product = this.products.find(p => p.key === this.status.product);
            const amount = this.status.amount || 1;
            if (!product || !product.components) {
                return [{ key: this.status.product, name: product ? product.name : this.status.product, amount }];
            }
            return Object.entries(product.components).map(([key, quantity]) => ({
                key,
                name: this.products.find(p => p.key === key)?.name || key,
                amount: quantity * amount,
            }));
        },
        available_shipping_options() {
            return this.shipping_regions.find(dest => dest.key === this.form.shipping_region)?.options || [];
        },
        countryOptions() {
            const destination = this.shipping_regions.find(d => d.key === this.form.shipping_region);
            if (!destination) return [];
            // Countries the management added are not in the list above, the service sends their names
            return destination.countries
                .map(code => allCountries.find(c => c.value === code) || { value: code, label: this.country_names[code] || code })
                .sort((a, b) => a.label.localeCompare(b.label));
        },
        // Where a looked up request stands, -1 without a request or after a cancellation
        tracker_index() {
            return ['pending_review', 'reserved', 'pending_payment', 'pending_shipment', 'shipped', 'closed'].indexOf(this.status.status);
        },
        // Shipping of the looked up request as text, e.g. "DHL Paket · Germany"
        status_shipping() {
            const region = this.shipping_regions.find(r => r.key === this.status.shipping_region);
            const option = region?.options.find(o => o.key === this.status.shipping_method);
            return option ? option.name + ' · ' + region.name : '';
        },
        // Where to pay, as the service sends it while a request waits for payment. Nothing of it is part of this page.
        payment_rows() {
            const payment = this.status.payment;
            if (!payment) return [];
            const labels = {'amount': 'Betrag', 'receiver': 'PayPal-Empfänger', 'note': 'Bemerkung', 'holder': 'Empfänger', 'address': 'Adresse', 'iban': 'IBAN', 'bic': 'BIC/SWIFT', 'bank': 'Bank', 'reference': 'Verwendungszweck'};
            const d = payment.details || {};
            const rows = payment.option === 'paypal'
                ? [['amount', payment.amount + ' €'], ['receiver', d.receiver], ['note', payment.reference]]
                : [['amount', payment.amount + ' €'], ['holder', d.holder], ['address', d.address], ['iban', d.iban], ['bic', d.bic], ['bank', d.bank], ['reference', payment.reference]];
            return rows.filter(([, value]) => value).map(([key, value]) => ({ key, label: labels[key], value }));
        },
        admin_country() {
            const code = this.status.country;
            return allCountries.find(c => c.value === code)?.label || this.country_names[code] || code;
        },
        // Logged in: the looked up order with the details the order card shows
        admin_order() {
            const order = this.status;
            const region = this.shipping_regions.find(r => r.key === order.shipping_region);
            return {
                ...order,
                product_details: this.products.find(p => p.key === order.product),
                shipping_details: region?.options.find(o => o.key === order.shipping_method),
                payment_details: this.payment_options.find(o => o.key === order.payment_option),
                country_details: { name: this.admin_country },
            };
        },
        admin_component_names() {
            return Object.fromEntries(this.products.map(p => [p.key, p.name]));
        },
        tracker_steps() {
            return ['Prüfung', 'Reserviert', 'Zahlung', 'Vorbereitung', 'Verschickt', 'Abgeschlossen'];
        },
        // The request line by line, like a receipt: the parts, what the kit saves, the quantity and later the shipping
        summary_lines() {
            const product = this.current_product;
            if (!product || !(product.price > 0)) return [];
            const euro = value => value.toFixed(2) + ' €';
            const lines = [];
            const parts = this.kit_selected ? this.visible_parts.filter(p => p.selected) : [];
            if (parts.length > 1) {
                parts.forEach(p => lines.push({ key: p.key, type: 'part', label: p.name, value: euro(this.singleProduct(p.key)?.price || 0) }));
                if (this.kit_saving > 0) lines.push({ key: 'saving', type: 'saving', label: 'Kit-Rabatt', value: '− ' + euro(this.kit_saving) });
            }
            lines.push({ key: 'amount', type: 'sum', label: 'Anzahl: ' + this.form.amount, value: euro(product.price * this.form.amount) });
            if (this.step_index > this.steps.indexOf('product')) {
                const shipping = this.available_shipping_options.find(o => o.key === this.form.shipping_method);
                if (shipping) {
                    lines.push({ key: 'shipping', type: 'shipping', label: 'Versand (' + shipping.name + ')', value: euro(shipping.price) });
                    lines.push({ key: 'total', type: 'total', label: 'Voraussichtliche Summe', value: euro(this.total_price) });
                }
            }
            return lines;
        },
        // The total below the form: shipping only counts once it has been chosen
        running_total() {
            if (this.current_step !== 'product') return this.total_price;
            return (this.current_product ? this.current_product.price : 0) * this.form.amount;
        },
        total_price() {
            const product = this.products.find(p => p.key === this.form.product);
            const destination = this.shipping_regions.find(d => d.key === this.form.shipping_region);
            const shipping = destination?.options.find(o => o.key === this.form.shipping_method);

            // Calculate total
            const productPrice = (product ? product.price : 0) * this.form.amount;
            const shippingPrice = shipping ? shipping.price : 0;

            return (productPrice + shippingPrice);
        },
        current_step() {
            return this.steps[this.step_index];
        },
        summary_rows() {
            const f = this.form;
            const labels = this.summary_labels;
            const product = this.products.find(p => p.key === f.product);
            const region = this.shipping_regions.find(r => r.key === f.shipping_region);
            const method = this.available_shipping_options.find(o => o.key === f.shipping_method);
            const country = allCountries.find(c => c.value === f.country);
            const payment = this.payment_options.find(o => o.key === f.payment_option);

            return [
                { key: 'product', step: 'product', label: labels.product, value: f.amount + ' × ' + (product ? product.name : '—') },
                { key: 'model', step: 'system', label: labels.model, value: f.model },
                { key: 'shipping', step: 'shipping', label: labels.shipping, value: (method ? method.name : '—') + ' (' + (region ? region.name : '—') + ')' },
                { key: 'address', step: 'address', label: labels.address, value: [f.name, f.address_extra, f.street, f.zip + ' ' + f.city, country ? country.label : f.country].filter(Boolean).join(', ') },
                { key: 'contact', step: 'contact', label: labels.contact, value: [f.fullname, f.email, f.discord].filter(Boolean).join(', ') },
                { key: 'payment', step: 'payment', label: labels.payment, value: payment ? payment.name : '—' },
            ];
        },
        last_update() {
            return dayjs.unix(this.status.updated_timestamp).fromNow();
        }
    },
    mounted() {
        // A link like /order?request=A1B2C3D4 opens the request right away
        const request = new URLSearchParams(window.location.search).get('request');
        if (request && /^[A-Za-z0-9]{8}$/.test(request)) {
            this.orderHash = request.toUpperCase();
            this.checkOrder();
        }
    },
    methods: {
        productAvailabilityText(product) {
            if (product.available_units > 0) return '';

            const now = dayjs().unix();
            if (product.available_timestamp > now) {
                return 'Voraussichtlich verfügbar ' + dayjs.unix(product.available_timestamp).fromNow() + '.';
            } else if (product.available_timestamp < now && product.available_timestamp > 0) {
                return 'Es scheint eine Verzögerung zu geben - erwartet war ' + dayjs.unix(product.available_timestamp).fromNow() + '.';
            }

            if (product.available) {
                return 'Aktuell nicht auf Lager - deine Bestellung wird reserviert, bis wieder Bestand da ist.';
            }
            return 'Aktuell nicht auf Lager.';
        },
        showModal(title, text) {
            this.modalOpen = true;
            this.result_title = title;
            this.result_text = text;
        },
        // The product that is one part only
        singleProduct(key) {
            return this.products.find(p => {
                const keys = Object.keys(p.components || {});
                return keys.length === 1 && keys[0] === key;
            });
        },
        // The kit a click on a part leads to: the largest one that fits, nothing if the last part would go
        kitAfterToggle(key) {
            const selected = Object.keys(this.current_product?.components || {});
            const size = p => Object.keys(p.components).length;
            const within = (p, allowed) => Object.keys(p.components).every(c => allowed.includes(c));
            const removing = selected.includes(key);
            const allowed = removing ? selected.filter(c => c !== key) : [...selected, key];
            const fitting = this.kit_products.filter(p => within(p, allowed) && (removing || p.components[key]));
            return fitting.sort((a, b) => size(b) - size(a))[0] || null;
        },
        togglePart(part) {
            if (part.disabled) return;
            this.form.product = part.target.key;
            this.last_kit = part.target.key;
        },
        chooseKit() {
            this.form.product = this.kit_choice.key;
        },
        showInfo(product) {
            this.info_title = product.name;
            this.info_html = product.info;
            this.infoOpen = true;
        },
        // The server stores one text: system and model, e.g. "TC:BUS: TCS ISH3030"
        updateModel() {
            const system = this.intercom_systems.find(s => s.key === this.model_system);
            const name = this.model_name.trim();
            this.form.model = name ? (system && system.key !== 'other' ? system.name + ': ' : '') + name : '';
        },
        validate_step(step) {
            const f = this.form;
            const emailRegex = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
            const checks = {
                system: { model: !!f.model },
                address: {
                    name: !!f.name,
                    street: !!f.street && f.street.split(' ').length >= 2 && /\d/.test(f.street),
                    zip: !!f.zip,
                    city: !!f.city,
                    country: !!f.country
                },
                contact: { fullname: !!f.fullname, email: emailRegex.test(f.email) }
            }[step] || {};

            let valid = true;
            for (const [field, ok] of Object.entries(checks)) {
                this.errors[field] = !ok;
                if (!ok) valid = false;
            }
            return valid;
        },
        next_step() {
            this.go_to(this.step_index + 1, true);
        },
        go_to(index, force = false) {
            if (index < 0 || index >= this.steps.length) return;
            if (!force && index > this.max_step) return;

            // Every step on the way forward has to be valid
            for (let i = this.step_index; i < index; i++) {
                if (!this.validate_step(this.steps[i])) {
                    this.step_index = i;
                    this.showModal("Entschuldigung!", "Bitte fülle alle erforderlichen Felder aus, um fortzufahren.");
                    return;
                }
            }

            this.step_index = index;
            this.max_step = Math.max(this.max_step, index);
        },
        async fetchProductData() {
            try {
                const res = await api.get('/products', { withCredentials: true });

                this.availability_extra_text = res.data.availability_extra_text;

                // merge into products
                if (res.data.products) {
                    this.products = this.products.map(p => {
                        const override = res.data.products.find(x => x.key === p.key);
                        return override ? { ...p, price: override.price, available: override.available, components: override.components, available_units: override.available_units, available_timestamp: override.available_timestamp } : p;
                    });
                }

                // merge shipping regions
                if (res.data.shipping_regions) {
                    this.shipping_regions = this.shipping_regions.map(r => {
                        const override = res.data.shipping_regions.find(x => x.key === r.key);
                        if (!override) return r;

                        // Only options the service offers. New ones have no texts here and show the name of the service.
                        const offered = override.options || r.options;
                        const mergedOptions = offered.map(optOverride => {
                            const opt = r.options.find(o => o.key === optOverride.key);
                            return opt ? { ...opt, ...optOverride, name: opt.name } : { icon: '', details: '', ...optOverride };
                        });

                        // destructure name out of override so it doesn't overwrite r.name
                        const { name: _ignored, ...restOverride } = override;

                        return { 
                            ...r, 
                            ...restOverride, 
                            options: mergedOptions 
                        };
                    });
                }

                this.country_names = res.data.country_names || {};

                // Payment options the management switched off are not offered
                if (res.data.payment_options) {
                    this.payment_options = this.payment_options.filter(o => res.data.payment_options.some(p => p.key === o.key));
                }

                // The preselected values may not be offered any more
                const region = this.shipping_regions.find(r => r.key === this.form.shipping_region);
                if (region && !region.options.some(o => o.key === this.form.shipping_method)) {
                    this.form.shipping_method = region.options[0]?.key || '';
                }
                if (region && !region.countries.includes(this.form.country)) {
                    this.form.country = region.countries.includes(region.defaultCountry) ? region.defaultCountry : region.countries[0];
                }
                if (!this.payment_options.some(o => o.key === this.form.payment_option)) {
                    this.form.payment_option = this.payment_options[0]?.key || '';
                }
            } catch (err) {
                console.error('Failed to fetch product data:', err);
            }
        },
        async submit() {
            // Pressing enter in a field only moves on to the next step
            if (this.current_step !== 'summary') {
                this.next_step();
                return;
            }

            this.processing = true;

            api.post('/order', this.form, { 
                withCredentials: true 
            })
            .then(response => {
                this.processing = false;
                this.showModal("Erhalten!", "Vielen Dank. Ich melde mich so schnell wie möglich bei dir.");
                this.status = response.data;
                this.step_index = 0;
                this.max_step = 0;

                this.fetchProductData();
            })
            .catch(error => {
                this.processing = false;
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Etwas ist schiefgelaufen. Bitte versuche es später erneut.'));
            });
        },
        async closeOrder() {
            if (!confirm('Bist du dir sicher dass du die Bestellung abschließen möchtest?')) return;
            api.post('/order/close', {}, { 
                withCredentials: true 
            })
            .then(response => {
                this.status = response.data;
            })
            .catch(error => {
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Etwas ist schiefgelaufen. Bitte versuche es später erneut.'));
            });
        },
        async openTracking() {
            if(!this.status) {
                alert('Missing order data!');
                return;
            }

            window.open('https://www.dhl.de/de/privatkunden/dhl-sendungsverfolgung.html?piececode=' + this.status.tracking);
        },
        async updateOrderStatus() {
            if(!this.status) {
                alert('Die Bestelldetails stehen nicht zur Verfügung!');
                return;
            }

            if (!confirm('Bist du dir sicher dass du den Bestellstatus aktualisieren möchtest?')) return;

            if(this.status.shipping_method == 'tracking' && this.status.status == 'pending_shipment') {
                const trackingUrl = prompt('Trackingdaten angeben:');
                if (!trackingUrl) {
                    alert('Keine Trackingdaten angegeben! Wird abgebrochen!');
                    return;
                }
                this.setNextStep(trackingUrl);
            } else {
                this.setNextStep('');
            }
        },
        async setNextStep(tracking) {
            api.post('/order/next', { tracking }, { 
                withCredentials: true 
            })
            .then(response => {
                this.showModal("Aktualisiert!", "Der Bestellstatus wurde erfolgreich aktualisiert!");
                this.status = response.data;
            })
            .catch(error => {
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Der Bestellstatus konnte nicht aktualisiert werden!'));
            });
        },
        // Copies a payment value, without the unit of the amount
        async copyValue(row) {
            try {
                await navigator.clipboard.writeText(row.key === 'amount' ? row.value.replace(' €', '') : row.value);
                this.copied = row.key;
                setTimeout(() => { if (this.copied === row.key) this.copied = ''; }, 2000);
            } catch (error) {
                // No clipboard access: the value can still be selected by hand
            }
        },
        async refreshStatus() {
            const { data } = await api.get('/order', { withCredentials: true });
            this.status = data;
        },
        // Logged in: asks before something is done to the looked up order, in a dialog that says what happens
        ask(question) {
            return this.$refs.dialog.ask(question);
        },
        // Runs one of the actions of the management on the looked up order, then shows it again
        async adminAction(action, failed, done = () => this.refreshStatus()) {
            this.processing = true;
            try {
                if (await action()) await done();
            } catch (error) {
                console.log(error);
                this.showModal("Oops!", this.getErrorMessage(error, failed));
            } finally {
                this.processing = false;
            }
        },
        // Confirming a payment prints the labels first
        adminNext() {
            return this.adminAction(() => advanceOrder(api, this.status, order => this.$refs.printer.printLabels(order), this.ask), 'Failed to update order status!');
        },
        adminBack() {
            return this.adminAction(() => stepBackOrder(api, this.status, this.ask), 'Failed to move the order back!');
        },
        adminCancel() {
            return this.adminAction(() => cancelOrder(api, this.status, this.ask), 'Failed to cancel order!');
        },
        // After deleting the cancelled order it goes on in the order management
        adminDelete() {
            return this.adminAction(() => deleteOrder(api, this.status, this.ask), 'Failed to delete order!', async () => {
                await api.post('/order/reset', {}, { withCredentials: true }).catch(() => {});
                window.location.href = '/order-management';
            });
        },
        async adminNote(text) {
            try {
                this.status.note = await saveOrderNote(api, this.status, text);
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to save the note!'));
            }
        },
        async adminMail(subject, message) {
            this.processing = true;
            try {
                this.status.messages = await sendOrderMail(api, this.status, subject, message);
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to send the mail!'));
            } finally {
                this.processing = false;
            }
        },
        async adminResend() {
            this.processing = true;
            try {
                if (await resendOrderMail(api, this.status, this.ask)) {
                    this.status.mail_problem = null;
                    this.showModal("Sent!", "The mail was sent again.");
                }
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to send the mail again!'));
            } finally {
                this.processing = false;
            }
        },
        async adminEmail() {
            try {
                const email = await changeOrderEmail(api, this.status, this.ask);
                if (email === false) return;
                this.status.email = email;
                this.status.mail_problem = null;
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to change the mail address!'));
            }
        },
        async adminDismissProblem() {
            try {
                await dismissMailProblem(api, this.status);
                this.status.mail_problem = null;
            } catch (error) {
                this.showModal("Oops!", this.getErrorMessage(error, 'Failed to dismiss the mark!'));
            }
        },
        async resetOrder() {
            api.post('/order/reset', {}, { 
                withCredentials: true 
            })
            .then(response => {
                this.status = response.data;
            })
            .catch(error => {
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Etwas ist schiefgelaufen. Bitte versuche es später erneut.'));
            });
        },
        async cancelOrder() {
            if (!confirm('Bist du dir sicher dass du die Bestellung stornieren möchtest?')) return;
            api.post('/order/cancel', {}, { 
                withCredentials: true 
            })
            .then(response => {
                this.status = response.data;
            })
            .catch(error => {
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Etwas ist schiefgelaufen. Bitte versuche es später erneut.'));
            });
        },
        async checkOrder() {
            if (!this.orderHash) return;

            try {
                await api.get(`/order/${this.orderHash}/details`, { withCredentials: true });

                const { data: statusData } = await api.get('/order', { withCredentials: true });
                this.status = statusData;

                if (this.status.status === 'none') {
                    this.showModal("Entschuldigung!", "Diese Bestellung existiert nicht! Bitte überprüfe die Bestellnummer.");
                }
            } catch (error) {
                this.showModal("Entschuldigung!", this.getErrorMessage(error, 'Etwas ist schiefgelaufen. Bitte versuche es später erneut.'));
            }
        },
        getErrorMessage(error, defaultMessage = "Etwas ist schiefgelaufen. Bitte versuche es später erneut.") {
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

<style scoped>
/* Form on the left, help on the right. Below 1100px the help moves under the form. */
.order_layout {
    display: grid;
    grid-template-columns: minmax(0, 1fr) 256px;
    align-items: start;
    gap: 48px;
    margin-top: 24px;
}

.order_main {
    min-width: 0;
}

/* Looks like the "On this page" outline of the other pages: a line at the left, small text, no boxes */
.order_aside {
    position: sticky;
    top: calc(var(--vp-nav-height) + 32px);
    display: flex;
    flex-direction: column;
    gap: 24px;
    border-left: 1px solid var(--vp-c-divider);
    padding-left: 16px;
    font-size: 13px;
}

.aside_card {
    display: flex;
    flex-direction: column;
    gap: 8px;
}

.aside_card > b {
    line-height: 32px;
    font-size: 14px;
    font-weight: 600;
    color: var(--vp-c-text-1);
}

.aside_card input[type=text] {
    margin: 0;
    font-size: 13px;
    text-transform: uppercase;
}

.aside_card input[type=text]::placeholder {
    text-transform: none;
}

.how_steps {
    display: flex;
    flex-direction: column;
    gap: 8px;
    margin: 0;
    padding: 0;
    list-style: none;
}

.how_steps li {
    display: flex;
    gap: 10px;
    margin: 0;
}

.how_steps li b {
    line-height: 22px;
    font-size: 13px;
    font-weight: 500;
    color: var(--vp-c-text-2);
}

.how_steps li .number {
    flex: none;
    width: 22px;
    height: 22px;
    font-size: 12px;
}

.how_note {
    margin: 8px 0 0;
    line-height: 20px;
    font-size: 13px;
    color: var(--vp-c-text-3);
}



/* Too narrow for a sidebar: its content follows the form as a normal section of the page */
@media (max-width: 1100px) {
    .order_layout {
        grid-template-columns: minmax(0, 1fr);
        gap: 32px;
    }

    .order_aside {
        position: static;
        gap: 24px;
        border-left: 0;
        padding: 24px 0 0;
        border-top: 1px solid var(--vp-c-divider);
        font-size: 14px;
    }

    .aside_card {
        min-width: 0;
    }

    /* The request number does not need the whole width of the page */
    .aside_card > input[type=text],
    .aside_card > .VPButton {
        max-width: 420px;
    }

    .aside_card > b {
        font-size: 16px;
    }

    .aside_card input[type=text] {
        font-size: 14px;
    }

    .how_steps li b,
    .how_note {
        font-size: 14px;
    }
}

.wizard_intro {
    display: flex;
    flex-direction: column;
    gap: 2px;
    margin: 20px 0;
    line-height: 22px;
    font-size: 14px;
    color: var(--vp-c-text-2);
}

.wizard_intro b {
    font-size: 18px;
    line-height: 28px;
    color: var(--vp-c-text-1);
}

.how_steps .number {
    display: flex;
    align-items: center;
    justify-content: center;
    width: 26px;
    height: 26px;
    border-radius: 50%;
    background-color: var(--vp-c-default-soft);
    font-size: 13px;
    font-weight: 600;
    color: var(--vp-c-text-1);
}

/* A request that was looked up: one card with number, content, progress and below it what happens now */
.order_layout.single {
    grid-template-columns: minmax(0, 1fr);
}

.request_tracker {
    display: flex;
    flex-direction: column;
    gap: 20px;
    padding: 20px 24px;
    border-radius: 12px 12px 0 0;
    background-color: var(--vp-c-bg-soft);
}

.request_head {
    display: flex;
    align-items: baseline;
    flex-wrap: wrap;
    gap: 4px 14px;
    font-size: 14px;
    color: var(--vp-c-text-2);
}

.request_head b {
    font-size: 18px;
    color: var(--vp-c-text-1);
}

.request_head a {
    margin-left: auto;
    font-size: 13px;
    font-weight: 500;
    text-decoration: none;
    cursor: pointer;
    color: var(--vp-c-text-2);
}

.request_head a:hover {
    color: var(--vp-c-brand-1);
}

/* The status text continues the card instead of being a coloured box of its own */
.request_tracker + .custom-block {
    margin: 0;
    padding: 4px 24px 20px;
    border: 0;
    border-top: 1px solid var(--vp-c-divider);
    border-radius: 0 0 12px 12px;
    background-color: var(--vp-c-bg-soft);
    color: var(--vp-c-text-2);
}

/* Middle part: the requested package and below it its components */
.request_content {
    display: flex;
    flex-direction: column;
    gap: 10px;
    margin: 0 -24px;
    padding: 20px 24px 0;
    border-top: 1px solid var(--vp-c-divider);
}

.request_package {
    display: flex;
    flex-direction: column;
    gap: 2px;
}


.request_package b {
    font-size: 16px;
    color: var(--vp-c-text-1);
}

.request_items {
    display: flex;
    flex-direction: column;
    gap: 6px;
    margin: 0;
    padding: 0 0 0 14px;
    border-left: 2px solid var(--vp-c-divider);
    list-style: none;
}

.request_items li {
    display: flex;
    align-items: center;
    gap: 10px;
    margin: 0;
    line-height: 24px;
    font-size: 14px;
    color: var(--vp-c-text-2);
}


.request_meta {
    display: flex;
    flex-wrap: wrap;
    gap: 2px 20px;
    margin-top: -14px;
    font-size: 13px;
    color: var(--vp-c-text-3);
}

/* Logged in: the customer's details as in the order list */
.request_meta.admin {
    gap: 2px 14px;
}

.request_meta.admin span {
    display: flex;
    align-items: center;
    gap: 4px;
    overflow-wrap: anywhere;
}

.request_meta.admin svg {
    flex: none;
}

.request_meta.admin a {
    font-weight: inherit;
    text-decoration: none;
    color: inherit;
}

.request_meta.admin a:hover {
    color: var(--vp-c-brand-1);
}

/* The titles are written in capitals for the coloured boxes, here they read as a normal heading */
.request_tracker + .custom-block .custom-block-title {
    margin: 16px 0 4px;
    font-size: 18px;
    text-transform: lowercase;
    color: var(--vp-c-text-1);
}

.request_tracker + .custom-block .custom-block-title::first-letter {
    text-transform: uppercase;
}

.request_tracker + .custom-block p {
    max-width: 760px;
}

.request_next {
    font-size: 14px;
}

/* Logged in: the order as in the order management */
.request_tracker + .custom-block.admin_panel {
    padding-top: 20px;
}

/* Payment details: label, value, copy */
.payment_rows {
    display: grid;
    grid-template-columns: max-content minmax(0, 1fr) max-content;
    align-items: baseline;
    gap: 8px 20px;
    max-width: 560px;
    margin: 16px 0;
    padding: 14px 18px;
    border-radius: 10px;
    background-color: var(--vp-c-bg);
    font-size: 14px;
}

.payment_rows .label {
    font-size: 13px;
    color: var(--vp-c-text-3);
}

.payment_rows b {
    overflow-wrap: anywhere;
    font-weight: 600;
    color: var(--vp-c-text-1);
    user-select: all;
}

.payment_rows a {
    font-size: 13px;
    font-weight: 500;
    text-decoration: none;
    cursor: pointer;
}

/* Actions stand a little apart from the text, in one row */
.request_tracker + .custom-block p:has(.VPButton) {
    display: flex;
    flex-wrap: wrap;
    gap: 10px;
    margin-top: 16px;
}

.request_head .VPBadge {
    margin-left: 6px;
    vertical-align: middle;
    transform: none;
}

.request_next b {
    color: var(--vp-c-text-1);
}

.wizard_total {
    font-size: 14px;
    color: var(--vp-c-text-2);
}

.wizard_total b {
    color: var(--vp-c-text-1);
}

@media (max-width: 600px) {
    .wizard_total span {
        display: none;
    }
}

/* Systems are compact cards with one line below the name, the model is asked once below them */
.system_row .firmware_option .checkmark {
    padding: 14px 16px;
}

.system_row .firmware_option .checkmark .details {
    padding-top: 2px;
    line-height: 20px;
    font-size: 13px;
    font-weight: 400;
    color: var(--vp-c-text-3);
}

.model_field {
    margin-top: 16px;
    max-width: 420px;
}

/* Product name at the left, price fixed at the right, so a long name wraps without pushing the price down */
.product_title {
    display: flex;
    align-items: flex-start;
    justify-content: space-between;
    gap: 10px;
}

.product_title .VPBadge {
    flex: none;
    margin: 1px 0 0;
    white-space: nowrap;
    transform: none;
}

/* Kit builder: the parts of the Doorman S3 to tick one below the other. The wizard lays its option rows out as a grid. */
.fw_wizard .kit_parts {
    display: flex;
    flex-direction: column;
    flex-wrap: nowrap;
    gap: 12px;
    margin-bottom: 0;
}

.kit_parts .kit_part {
    flex: 0 0 auto;
    max-width: 100%;
}

.kit_part .checkmark {
    flex-direction: row;
    align-items: center;
    gap: 14px;
    padding: 14px 16px;
}

/* A part that cannot be taken out, the last one of a kit, is not greyed out */
.kit_parts .kit_part input:checked[disabled] ~ .checkmark {
    opacity: 1;
    cursor: default;
}

.kit_check {
    flex: none;
    display: flex;
    align-items: center;
    justify-content: center;
    width: 20px;
    height: 20px;
    border-radius: 6px;
    border: 2px solid var(--vp-c-divider);
    background-color: var(--vp-c-bg);
    transition: background-color 0.25s, border-color 0.25s;
}

.kit_part input:checked ~ .checkmark .kit_check {
    border-color: var(--vp-button-brand-bg);
    background-color: var(--vp-button-brand-bg);
}

.kit_part input:checked ~ .checkmark .kit_check::after {
    content: '';
    width: 10px;
    height: 6px;
    margin-top: -2px;
    border-left: 2px solid var(--vp-button-brand-text);
    border-bottom: 2px solid var(--vp-button-brand-text);
    transform: rotate(-45deg);
}

.kit_thumb {
    flex: none;
    display: flex;
    align-items: center;
    justify-content: center;
    width: 64px;
    height: 56px;
    border-radius: 6px;
    background-color: var(--vp-c-default-soft);
}

.kit_thumb img {
    max-width: 54px;
    max-height: 46px;
    filter: drop-shadow(-1px 2px 3px rgba(0, 0, 0, 0.2));
}

.kit_text {
    flex: 1;
    min-width: 0;
    display: flex;
    flex-direction: column;
}

.kit_part .checkmark .details {
    padding-top: 2px;
    line-height: 20px;
    font-size: 13px;
    font-weight: 400;
}

.info-button.inline {
    position: static;
    width: 18px;
    height: 18px;
    margin-left: 4px;
    font-size: 11px;
    vertical-align: 2px;
}

/* What the request consists of, in the sidebar from the product step on */
.kit_summary .kit_image {
    display: flex;
    align-items: center;
    justify-content: center;
    height: 140px;
    padding: 10px;
    border-radius: 8px;
    background-color: var(--vp-c-bg-soft);
}

.kit_summary .kit_image img {
    max-width: 100%;
    max-height: 120px;
    filter: drop-shadow(-2px 4px 6px rgba(0, 0, 0, 0.2));
}

.kit_body {
    display: flex;
    flex-direction: column;
    gap: 8px;
    min-width: 0;
}

.kit_name {
    font-size: 15px;
    font-weight: 600;
    line-height: 22px;
    color: var(--vp-c-text-1);
}

.kit_lines {
    margin: 0;
    padding: 0;
    list-style: none;
    font-variant-numeric: tabular-nums;
}

.kit_lines li {
    display: flex;
    justify-content: space-between;
    gap: 12px;
    margin: 0;
    line-height: 24px;
    color: var(--vp-c-text-2);
}

.kit_lines li span:last-child {
    flex: none;
}

.kit_lines li.saving {
    color: var(--vp-c-brand-1);
}

.kit_lines li.sum,
.kit_lines li.shipping,
.kit_lines li.total {
    margin-top: 6px;
    padding-top: 6px;
    border-top: 1px solid var(--vp-c-divider);
}

.kit_lines li.sum,
.kit_lines li.total {
    font-weight: 600;
    color: var(--vp-c-text-1);
}

.kit_lines li.sum:first-child {
    margin-top: 0;
    padding-top: 0;
    border-top: 0;
}

.kit_summary .stock-hint {
    padding-top: 0;
    line-height: 18px;
}

/* Below the form on narrow screens: the picture at the left, the rest next to it */
@media (max-width: 1100px) {
    .kit_summary {
        display: grid;
        grid-template-columns: 150px minmax(0, 1fr);
        gap: 6px 16px;
        align-content: start;
    }

    .kit_summary > b {
        grid-column: 1 / -1;
    }

    .kit_summary .kit_image {
        grid-column: 1;
        height: 110px;
    }

    .kit_summary .kit_image img {
        max-height: 90px;
    }
}

@media (max-width: 480px) {
    .kit_summary {
        grid-template-columns: 110px minmax(0, 1fr);
    }
}

/* Steps of the form: numbered dots joined by a line that fills up as you go */
.order_stepper {
    display: flex;
    align-items: center;
    margin: 0;
    padding: 4px 0 0;
    list-style: none;
}

.order_stepper li {
    display: flex;
    flex: 1 1 auto;
    align-items: center;
    gap: 8px;
    margin: 0;
    font-size: 14px;
    font-weight: 500;
    white-space: nowrap;
    color: var(--vp-c-text-3);
}

.order_stepper li:last-child {
    flex: none;
}

.order_stepper li:not(:last-child)::after {
    flex: 1 1 auto;
    min-width: 8px;
    height: 2px;
    margin: 0 8px 0 2px;
    border-radius: 2px;
    background-color: var(--vp-c-divider);
    content: '';
    transition: background-color .25s;
}

.order_stepper .dot {
    display: flex;
    flex: none;
    align-items: center;
    justify-content: center;
    width: 28px;
    height: 28px;
    border-radius: 50%;
    background-color: var(--vp-c-default-soft);
    font-size: 13px;
    font-weight: 600;
    transition: color .25s, background-color .25s;
}

.order_stepper li.reachable {
    cursor: pointer;
    color: var(--vp-c-text-2);
}

.order_stepper li.reachable:hover .label {
    color: var(--vp-c-text-1);
}

.order_stepper li.done .dot {
    background-color: var(--vp-c-brand-soft);
    color: var(--vp-c-brand-1);
}

.order_stepper li.done::after {
    background-color: var(--vp-c-brand-1);
}

.order_stepper li.active {
    color: var(--vp-c-text-1);
}

.order_stepper li.active .dot {
    background-color: var(--vp-button-brand-bg);
    color: var(--vp-button-brand-text);
}

/* The steps are measured against their own box, so nothing else in the form is affected */
.stepper_box {
    container-type: inline-size;
}

/* Too narrow for all the names, whether the sidebar is next to the form or not: only the current step keeps its name */
@container (max-width: 840px) {
    .order_stepper li:not(.active) .label {
        display: none;
    }
}

/* The help starts level with the steps of the form */
.order_main .fw_wizard {
    margin-top: 0;
}

form {
    width: 100%
}

.form-element {
    margin-bottom: 1rem
}

.top {
    display: inline-block;
    width: 48%
}

.top label {
    display: block
}

.email-container {
    float: right
}

textarea,input[type=text],input[type=email],select {
    background-color: var(--vp-c-bg);
    width: 100%;
    font-size: 14px;
    border-radius: 8px;
    border: 1px solid var(--vp-c-divider);
    padding: 10px 12px;
    transition: color .25s,border-color .25s,background-color .25s;
    height: 40px;
    font-family: inherit;
    margin-top: .5rem
}

textarea:hover,input[type=text]:hover,input[type=email]:hover,select:hover {
    border: 1px solid var(--vp-button-brand-active-bg);
    transition: color .1s,border-color .1s,background-color .1s
}

textarea {
    height: 100px
}

.link-wrap {
    display: grid;
    grid-template-columns: 1fr 1fr
}

.submit {
    align-items: center;
    justify-content: center;
    display: flex;
    gap: 10px;
}

/* The request on the last step: the same receipt as in the sidebar, which is not shown there */
.summary_kit {
    display: grid;
    grid-template-columns: 220px minmax(0, 1fr);
    gap: 20px;
    margin: 16px 0;
    padding: 16px;
    border-radius: 12px;
    background-color: var(--vp-c-bg-soft);
    font-size: 14px;
}

.summary_kit .kit_image {
    display: flex;
    align-items: center;
    justify-content: center;
    align-self: start;
    height: 160px;
    padding: 10px;
    border-radius: 8px;
    background-color: var(--vp-c-default-soft);
}

.summary_kit .kit_image img {
    max-width: 100%;
    max-height: 140px;
    filter: drop-shadow(-2px 4px 6px rgba(0, 0, 0, 0.2));
}

.summary_kit .stock-hint {
    padding-top: 0;
    line-height: 18px;
}

@media (max-width: 600px) {
    .summary_kit {
        grid-template-columns: minmax(0, 1fr);
    }
}

.invalid {
  border: 1px solid var(--vp-c-red-2) !important;
}

.info-button {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  width: 24px;
  height: 24px;
  position: absolute;
  top: 32px;
  right: 32px;
  border-radius: 50%;
  border: 1px solid var(--vp-c-divider);
  background-color: var(--vp-c-bg);
  color: var(--vp-c-text-2);
  font-size: 12px;
  font-weight: 600;
  font-style: italic;
  font-family: Georgia, serif;
  line-height: 1;
  cursor: pointer;
  transition: color .25s, border-color .25s;
}

.info-button:hover {
  color: var(--vp-c-brand-1);
  border-color: var(--vp-c-brand-1);
}

.info-content :deep(p) {
  margin: 0 0 12px 0;
  max-width: 520px;
}

.info-content :deep(p:last-child) {
  margin-bottom: 0;
}

.stock-hint {
  font-size: 12px;
  color: var(--vp-c-text-3);
  padding-top: 6px;
}

.amount-control {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
  margin-top: 10px;
  padding-top: 15px;
  border-top: solid 1px var(--vp-c-default-soft);
}

.amount-control button {
    height: 25px !important;
    line-height: 25px !important;
}

.amount-control span {
  width: 64px;
  text-align: center;
  font-weight: 600;
  font-size: 14px;
}
</style>


# Hol dir deinen Doorman

Im Rahmen dieses **Open-Source- und Community-Projekts** stelle ich **gelegentlich vollständig gelötete Doorman-Hardware** zur Verfügung.  
Die [Doorman-Firmware](guide/firmware/installation) ist bereits vorinstalliert, sodass du sie direkt in dein Home Assistant Setup einbinden kannst – ganz ohne Stress.

<div v-if="availability_extra_text" class="warning custom-block">
    <p class="custom-block-title">ANKÜNDIGUNG</p>
    <p v-html="availability_extra_text"></p>
</div>

<ContactModal :show="modalOpen" @close="modalOpen = false">
    <template #header>
        <h3>{{ result_title }}</h3>
    </template>
    <template #body>
        {{ result_text }}
    </template>
</ContactModal>

<ContactModal :show="infoOpen" @close="infoOpen = false">
    <template #header>
        <h3>{{ info_title }}</h3>
    </template>
    <template #body>
        <div class="info-content" v-html="info_html"></div>
    </template>
</ContactModal>

<div class="order_layout" :class="{ single: status.status != 'none' || current_step === 'summary' }">
<div class="order_main">
<div v-if="tracker_index >= 0 || status.status == 'cancelled'" class="request_tracker">
    <div class="request_head">
        <b v-if="user && status.id > 0">Order from {{ status.fullname }} <Badge v-if="status.status == 'cancelled'" type="danger" text="Storniert" /></b>
        <b v-else>Anfrage #{{ status.hash }} <Badge v-if="status.status == 'cancelled'" type="danger" text="Storniert" /></b>
        <a @click="resetOrder">Andere Anfrage abrufen</a>
    </div>
    <div v-if="user && status.id > 0" class="request_meta admin">
        <span><PepiconsPopHash /> {{ status.hash }}</span>
        <span><MingcuteTimeFill /> {{ dayjs.unix(status.timestamp).format('DD.MM.YYYY') }}</span>
        <span v-if="status.email"><IonMail /> <a :href="'mailto:' + status.email">{{ status.email }}</a></span>
        <span v-if="status.discord"><IcBaselineDiscord /> {{ status.discord }}</span>
        <span v-if="status.model"><PhCpuBold /> {{ status.model }}</span>
        <span><IconMdiUpdate /> Letzte Änderung {{ last_update }}</span>
    </div>
    <div v-else class="request_meta">
        <span>Angefragt am {{ dayjs.unix(status.timestamp).format('DD.MM.YYYY') }}</span>
        <span v-if="status_shipping">{{ status_shipping }}</span>
        <span>Letzte Änderung {{ last_update }}</span>
    </div>
    <ol v-if="tracker_index >= 0" class="order_stepper">
        <li v-for="(step, index) in tracker_steps" :key="step" :class="{ done: index < tracker_index, active: index === tracker_index }" :aria-current="index === tracker_index ? 'step' : undefined"><span class="dot">{{ index < tracker_index ? '✓' : index + 1 }}</span><span class="label">{{ step }}</span></li>
    </ol>
    <div v-if="!(user && status.id > 0)" class="request_content">
        <div class="request_package">
            <b>{{ status.amount }} &times; {{ products.find(p => p.key === status.product)?.name || status.product }}</b>
        </div>
        <ul class="request_items">
            <li v-for="item in status_components" :key="item.key">
                <span>{{ item.amount }} &times; {{ item.name }}</span>
            </li>
        </ul>
    </div>
</div>
<div v-if="user && status.id > 0" class="info custom-block admin_panel">
    <OrderCard flat :order="admin_order" :component-names="admin_component_names" :processing="processing" @next="adminNext" @back="adminBack" @cancel="adminCancel" @delete="adminDelete" @note="adminNote" @mail="adminMail" @dismiss-problem="adminDismissProblem" @resend="adminResend" @email="adminEmail">
        <template #actions>
            <VPButton theme="alt" text="All orders" href="/order-management" />
        </template>
    </OrderCard>
    <LabelPrinter ref="printer" @error="showModal" />
    <OrderDialog ref="dialog" />
</div>
<div v-else-if="status.status == 'error'" class="danger custom-block">
    <p class="custom-block-title">SORRY</p>
    <p>Das Anfrageformular ist derzeit nicht verfügbar. Wahrscheinlich arbeite ich bereits an einer Lösung – bitte versuche es später erneut oder kontaktiere mich direkt in der Zwischenzeit.</p>
</div>
<div v-else-if="status.status == 'pending_review'" class="warning custom-block">
    <p class="custom-block-title">ÜBERPRÜFUNG AUSSTEHEND</p>
    <p>Ich habe deine Anfrage erhalten und werde diese mit dir prüfen, um die Kompatibilität abzuklären. Du wirst benachrichtigt, sobald die Überprüfung abgeschlossen ist.</p>
    <p class="request_next"><b>Als Nächstes:</b> Sobald ein Gerät verfügbar ist, wird es für dich reserviert.</p>
    <p>
        <VPButton theme="alt" text="Anfrage stornieren" @click="cancelOrder" />
    </p>
</div>
<div v-else-if="status.status == 'reserved'" class="warning custom-block">
    <p class="custom-block-title">RESERVIERT</p>
    <p>Alles oben Aufgeführte ist für dich reserviert. Du bekommst die Zahlungsinformationen, sobald alles vorbereitet ist.</p>
    <p>
        <VPButton theme="alt" text="Bestellung stornieren" @click="cancelOrder" />
    </p>
</div>
<div v-else-if="status.status == 'pending_payment'" class="warning custom-block">
    <p class="custom-block-title">ZAHLUNG AUSSTEHEND</p>
    <p>Deine Bestellung ist bereit für den nächsten Schritt. Bitte führe die Zahlung gemäß den bereitgestellten Anweisungen durch, damit ich mit der Bearbeitung des Versands fortfahren kann.</p>
    <div v-if="payment_rows.length" class="payment_rows">
        <template v-for="row in payment_rows" :key="row.key">
            <span class="label">{{ row.label }}</span>
            <b>{{ row.value }}</b>
            <a @click="copyValue(row)">{{ copied === row.key ? 'Kopiert' : 'Kopieren' }}</a>
        </template>
    </div>
    <p v-if="status.payment?.option === 'paypal'" class="request_next">Bitte als <b>Freunde &amp; Familie</b> senden, nicht als Waren &amp; Dienstleistungen, damit keine Gebühren anfallen.</p>
    <p class="request_next"><b>Als Nächstes:</b> Sobald deine Zahlung eingegangen ist, wird der Versand vorbereitet.</p>
</div>
<div v-else-if="status.status == 'pending_shipment'" class="tip custom-block">
    <p class="custom-block-title">VERSAND WIRD VORBEREITET</p>
    <p>
        Deine Bestellung wird für den Versand vorbereitet und wird bald versendet. Sobald sie verschickt wurde, erhälst du ein Update mit den Versanddetails. Vielen Dank für deine Geduld!
    </p>
    <p v-if="user">
        <VPButton text="Mark as shipped" @click="updateOrderStatus" />
    </p>
</div>
<div v-else-if="status.status == 'shipped'" class="tip custom-block">
    <p class="custom-block-title">BESTELLUNG VERSCHICKT</p>
    <p>
        Gute Nachrichten! Deine Bestellung wurde {{last_update}} versandt und sollte normalerweise innerhalb einer Woche eintreffen.
        <br>
        Bitte beachte, dass der Zoll gelegentlich zu leichten Verzögerungen führen kann.
        <br><br>Sobald die Lieferung erfolgt ist, informiere mich bitte hier. Vielen Dank!
    </p>
    <p v-if="user" style="display:flex;gap: 10px;">
        <VPButton v-if="status.tracking" theme="alt" text="Tracking" @click="openTracking" />
        <VPButton text="Bestellung abschließen" @click="closeOrder" />
    </p>
    <p v-else style="display:flex;gap: 10px;">
        <VPButton v-if="status.tracking" theme="alt" text="Tracking" @click="openTracking" />
        <VPButton text="Ich habe meinen Doorman erhalten" @click="closeOrder" />
    </p>
</div>
<div v-else-if="status.status == 'closed'" class="tip custom-block">
    <p class="custom-block-title">DANKE</p>
    <p>
        Deine Bestellung wurde erfolgreich abgeschlossen. Ich hoffe, du hast viel Freude mit deinem Doorman 😊<br>
    </p>
    <p>
        <b>Schau dir doch gleich Mal den <a href="/de/guide/getting-started">Quickstart Guide</a> an.</b>
    </p>
    <p>
        Wenn du eine neue Bestellung aufgeben möchten, klicke bitte auf den Button unten.
    </p>
    <p>
        <VPButton text="Neue Bestellung" @click="resetOrder" />
    </p>
</div>
<div v-else-if="status.status == 'cancelled'" class="danger custom-block">
    <p class="custom-block-title">BESTELLUNG STORNIERT</p>
    <p>
        Deine Bestellung wurde storniert!<br>
        Wenn du eine neue Bestellung aufgeben möchten, klicke bitte auf den Button unten.
    </p>
    <p>
        <VPButton text="Neue Bestellung" @click="resetOrder" />
    </p>
</div>
<form v-else-if="status.status == 'none'" @submit.prevent="submit">
    <div class="fw_wizard">
        <div class="stepper_box">
        <ol class="order_stepper">
            <li v-for="(s, index) in steps" :key="s" :class="{ active: index === step_index, done: index < step_index, reachable: index <= max_step }" :aria-current="index === step_index ? 'step' : undefined" @click="go_to(index)"><span class="dot">{{ index < step_index ? '✓' : index + 1 }}</span><span class="label">{{ step_labels[s] }}</span></li>
        </ol>
        </div>
        <div class="wizard_intro">
            <b>{{ step_titles[current_step] }}</b>
            <span>{{ step_descriptions[current_step] }}</span>
        </div>
        <div v-if="current_step === 'system'">
            <div class="firmware_option_row system_row">
                <label class="firmware_option" v-for="system in intercom_systems" :key="system.key">
                    <input type="radio" class="reset_default" v-model="model_system" :value="system.key">
                    <span class="checkmark">
                        <div class="title">{{ system.name }}</div>
                        <div class="details">{{ system.details }}</div>
                    </span>
                </label>
            </div>
            <div class="form-element model_field">
                <label for="model">Modell deiner Innenstation</label>
                <input type="text" name="model" id="model" :placeholder="intercom_systems.find(s => s.key === model_system)?.examples ? 'z.B. ' + intercom_systems.find(s => s.key === model_system).examples.split(', ')[0] : 'Hersteller und Modell'" maxlength="60" v-model="model_name" :class="{ 'invalid': errors.model }" required />
            </div>
        </div>
        <div v-else-if="current_step === 'product'">
            <div class="firmware_option_row system_row half" v-if="compatible_products.length">
                <label class="firmware_option" v-if="kit_products.length">
                    <input type="radio" name="device" class="reset_default" :checked="kit_selected" @change="chooseKit()" :disabled="!kit_products.some(p => p.available)">
                    <span class="checkmark">
                        <div class="title product_title"><span>Doorman S3 <button v-if="singleProduct('core_board')?.info" type="button" class="info-button inline" title="Wofür ist das?" aria-label="Wofür ist das?" @click.prevent.stop="showInfo({ name: 'Doorman S3', info: singleProduct('core_board').info })">i</button></span><Badge v-if="kit_choice && kit_choice.price > 0" type="tip">{{ kit_choice.price.toFixed(2) }} €</Badge></div>
                        <div class="details">Core Board, Audio Extension und Enclosure - stell dir zusammen, was du brauchst.</div>
                        <div class="amount-control" v-if="kit_selected">
                            <VPButton theme="alt" type="button" text="-" @click="form.amount = Math.max(1, form.amount - 1)" />
                            <span class="font-semibold w-8 text-center">{{ form.amount }} {{ form.amount === 1 ? 'Stück' : 'Stück' }}</span>
                            <VPButton theme="alt" type="button" text="+" @click="form.amount = Math.min(max_items, form.amount + 1)" />
                        </div>
                    </span>
                </label>
                <label class="firmware_option" v-for="product in standalone_products" :key="product.key">
                    <input type="radio" name="device" class="reset_default" v-model="form.product" :value="product.key" :disabled="!product.available">
                    <span class="checkmark">
                        <div class="title product_title"><span>{{ product.name }} <button v-if="product.info" type="button" class="info-button inline" title="Wofür ist das?" aria-label="Wofür ist das?" @click.prevent.stop="showInfo(product)">i</button></span><Badge v-if="product.price > 0" type="tip">{{ product.price.toFixed(2) }} €</Badge></div>
                        <div class="details" v-html="product.details"></div>
                        <div class="stock-hint" v-if="productAvailabilityText(product)">{{ productAvailabilityText(product) }}</div>
                        <div class="amount-control" v-if="form.product == product.key">
                            <VPButton theme="alt" type="button" text="-" @click="form.amount = Math.max(1, form.amount - 1)" />
                            <span class="font-semibold w-8 text-center">{{ form.amount }} {{ form.amount === 1 ? 'Stück' : 'Stück' }}</span>
                            <VPButton theme="alt" type="button" text="+" @click="form.amount = Math.min(max_items, form.amount + 1)" />
                        </div>
                    </span>
                </label>
            </div>
            <h5 class="firmware_title_row" v-if="kit_selected">Stell dir dein Kit zusammen</h5>
            <div class="firmware_option_row kit_parts" v-if="kit_selected">
                <label class="firmware_option kit_part" v-for="part in visible_parts" :key="part.key">
                    <input type="checkbox" class="reset_default" :checked="part.selected" :disabled="part.disabled" @change="togglePart(part)">
                    <span class="checkmark">
                        <span class="kit_check" aria-hidden="true"></span>
                        <span class="kit_thumb" v-if="part.image"><img :src="part.image" alt="" /></span>
                        <span class="kit_text">
                            <span class="title product_title">
                                <span>{{ part.name }} <button v-if="part.info" type="button" class="info-button inline" title="Wofür ist das?" aria-label="Wofür ist das?" @click.prevent.stop="showInfo(part)">i</button></span>
                                <Badge v-if="part.price" type="tip">{{ part.price }}</Badge>
                            </span>
                            <span class="details">{{ part.details }}</span>
                            <span class="stock-hint" v-if="part.hint">{{ part.hint }}</span>
                        </span>
                    </span>
                </label>
            </div>
        </div>
        <div v-else-if="current_step === 'shipping'">
            <div class="firmware_option_row" :class="{ half: shipping_regions.length <= 2 }">
                <label class="firmware_option" v-for="destination in shipping_regions" :key="destination.key">
                    <input type="radio" class="reset_default" v-model="form.shipping_region" :value="destination.key">
                    <span class="checkmark">
                        <div class="icon" v-if="destination.icon"><component :is="destination.icon" /></div>
                        <div class="title">{{ destination.name }}</div>
                        <div class="details" v-html="destination.details"></div>
                    </span>
                </label>
            </div>
            <h5 class="firmware_title_row">Wie soll's verschickt werden?</h5>
            <div class="firmware_option_row" :class="{ half: available_shipping_options.length <= 2 }">
                <label class="firmware_option" v-for="option in available_shipping_options" :key="option.key">
                    <input type="radio" class="reset_default" :disabled="option.max_items != 0 && form.amount > option.max_items" v-model="form.shipping_method" :value="option.key">
                    <span class="checkmark">
                        <div class="icon" v-if="option.icon"><component :is="option.icon" /></div>
                        <div class="title">{{ option.name }} <Badge type="tip">{{ option.price.toFixed(2) }} €</Badge></div>
                        <div class="details" v-html="option.details"></div>
                    </span>
                </label>
            </div>
        </div>
        <div v-else-if="current_step === 'address'">
            <div class="form-element">   
                <label for="name">Name</label>
                <input type="text" name="name" id="name" placeholder="Max Mustermann" v-model="form.name" :class="{ 'invalid': errors.name }" required />
            </div>
            <div class="form-element">
                <label for="address_extra">Zusätzliche Adressinfos <Badge type="info">Optional</Badge></label>
                <input type="text" name="address_extra" id="address_extra" placeholder="" v-model="form.address_extra" />
            </div>
            <div class="form-element">
                <label for="street">Straße & Hausnummer</label>
                <input type="text" name="street" id="street" placeholder="Musterstraße 1" v-model="form.street" :class="{ 'invalid': errors.street }" required />
            </div>
            <div class="form-element top name-container">
                <label for="zip">Postleitzahl</label>
                <input type="text" name="zip" id="zip" placeholder="97080" v-model="form.zip" :class="{ 'invalid': errors.zip }" required />
            </div>
            <div class="form-element top email-container">
                <label for="city">Ort / Stadt</label>
                <input type="text" name="city" id="city" placeholder="Würzburg" v-model="form.city" :class="{ 'invalid': errors.city }" required />
            </div>
            <div class="form-element">
                <label for="city">Land</label>
                <select name="country" class="form-control" id="country" v-model="form.country" required>
                    <option v-for="country in countryOptions" :key="country.value" :value="country.value" :label="country.label">{{ country.label }}</option>
                </select>
            </div>
        </div>
        <div v-else-if="current_step === 'contact'">
            <div class="form-element">
                <label for="fullname">Name</label>
                <input type="text" name="fullname" id="fullname" placeholder="Max" v-model="form.fullname" :class="{ 'invalid': errors.fullname }" required />
            </div>
            <div class="form-element top name-container">
                <label for="email">E-Mail</label>
                <input type="email" name="email" id="email" placeholder="max@mustermann.net" v-model="form.email" :class="{ 'invalid': errors.email }" required />
            </div>
            <div class="form-element top email-container">
                <label for="discord">Discord-Tag <Badge type="info">Optional</Badge></label>
                <input type="text" name="discord" id="discord" placeholder="azonflo" v-model="form.discord" />
            </div>
            <h5 class="firmware_title_row">Noch was, das du mir sagen willst?</h5>
            <div class="form-element">
                <label for="discord">Notizen <Badge type="info">Optional</Badge></label>
                <textarea id="message" name="message" v-model="form.message" placeholder="Besondere Anforderungen oder sonstige Fragen?"></textarea>
            </div>
        </div>
        <div v-else-if="current_step === 'payment'">
            <div class="firmware_option_row" :class="{ half: payment_options.length <= 2 }">
                <label class="firmware_option" v-for="option in payment_options" :key="option.key">
                    <input type="radio" class="reset_default" v-model="form.payment_option" :value="option.key">
                    <span class="checkmark">
                        <div class="icon" v-if="option.icon"><component :is="option.icon" /></div>
                        <div class="title">{{ option.name }}</div>
                        <div class="details" v-html="option.details"></div>
                    </span>
                </label>
            </div>
        </div>
        <div v-else>
            <table class="fw_wizard_summary">
                <tbody>
                    <tr v-for="row in summary_rows" :key="row.key">
                        <td>{{ row.label }}</td>
                        <td><strong>{{ row.value }}</strong></td>
                        <td><a @click="go_to(steps.indexOf(row.step))">Ändern</a></td>
                    </tr>
                </tbody>
            </table>
            <div class="summary_kit" v-if="current_product">
                <div class="kit_image" v-if="current_product.image"><img :src="current_product.image" :alt="current_product.name" /></div>
                <div class="kit_body">
                    <div class="kit_name">{{ current_product.name }}</div>
                    <ul class="kit_lines" v-if="summary_lines.length">
                        <li v-for="line in summary_lines" :key="line.key" :class="line.type"><span>{{ line.label }}</span><span>{{ line.value }}</span></li>
                    </ul>
                    <div class="stock-hint" v-if="productAvailabilityText(current_product)">{{ productAvailabilityText(current_product) }}</div>
                </div>
            </div>
            <div class="warning custom-block" style="padding-top: 8px">
                Das ist nur ein unverbindlicher Kostenvoranschlag für das ausgewählte Produkt und Versand. Nach dem Absenden wird deine Anfrage zuerst geprüft und bei Bedarf für dich reserviert. Sobald dein Doorman verfügbar ist, bekommst du eine E-Mail mit der Zahlungsaufforderung.
            </div>
            <div class="tip custom-block">
                <p class="custom-block-title">BITTE BEACHTEN</p>
                <p>Dies ist <b>kein offizielles, kommerzielles oder zertifiziertes Produkt</b>.<br>Hardware und Firmware sind das Ergebnis von Reverse-Engineering und werden ohne jegliche <b>Garantie hinsichtlich Sicherheit, Zuverlässigkeit oder Kompatibilität</b> bereitgestellt.</p>
                <p>Diese Seite stellt <b>keinen Shop, Verkauf oder Bestellvorgang</b> dar.<br>Das Ausfüllen dieses Formulars ist lediglich eine <b>unverbindliche Interessensbekundung</b>, die mir hilft, die Nachfrage einzuschätzen und Anfragen zu organisieren</p>
            </div>
        </div>
        <div class="fw_wizard_nav custom-layout">
            <a class="btn alt" :class="{ hidden: step_index === 0 }" @click="go_to(step_index - 1)"><icon-mdi-chevron-left /> Zurück</a>
            <span v-if="current_step !== 'system' && current_step !== 'summary'" class="wizard_total"><span>Voraussichtliche Summe: </span><b>{{ running_total.toFixed(2) }} €</b></span>
            <a v-if="current_step !== 'summary'" class="btn" @click="next_step()">Weiter <icon-mdi-chevron-right /></a>
            <VPButton v-else type="submit" text="Anfrage absenden" :disabled="processing" />
        </div>
    </div>
</form>
<div v-else class="warning custom-block">
    <p class="custom-block-title">UNBEKANNTER STATUS</p>
    <p>Mit dieser Bestellung stimmt etwas nicht - der Status wird nicht erkannt. Bitte versuche es mit Zurücksetzen erneut, oder melde dich bei mir, falls das weiterhin passiert.</p>
    <p>
        <VPButton text="Zurücksetzen" @click="resetOrder" />
    </p>
</div>
</div>
<aside v-if="status.status == 'none' && current_step !== 'summary'" class="order_aside">
    <div class="aside_card kit_summary" v-if="step_index > 0 && current_product">
        <b>Dein Doorman</b>
        <div class="kit_image" v-if="current_product.image"><img :src="current_product.image" :alt="current_product.name" /></div>
        <div class="kit_body">
            <div class="kit_name">{{ current_product.name }}</div>
            <ul class="kit_lines" v-if="summary_lines.length">
                <li v-for="line in summary_lines" :key="line.key" :class="line.type"><span>{{ line.label }}</span><span>{{ line.value }}</span></li>
            </ul>
            <div class="stock-hint" v-if="productAvailabilityText(current_product)">{{ productAvailabilityText(current_product) }}</div>
        </div>
    </div>
    <div class="aside_card" v-if="step_index === 0">
        <b>So läuft es ab</b>
        <ol class="how_steps">
            <li title="Wähle deine Sprechanlage und was du brauchst. Die Anfrage ist kostenlos und unverbindlich."><span class="number">1</span><b>Anfrage senden</b></li>
            <li title="Ich prüfe, ob es zu deiner Innenstation passt. Du hörst nur von mir, wenn etwas unklar ist."><span class="number">2</span><b>Prüfung</b></li>
            <li title="Sobald ein Gerät verfügbar ist, wird es für dich reserviert und du bekommst die Zahlungsinformationen per Mail."><span class="number">3</span><b>Reservierung und Zahlung</b></li>
            <li title="Dein Doorman kommt mit vorinstallierter Firmware. Jedes Gerät unterstützt die Weiterentwicklung des Projekts."><span class="number">4</span><b>Versand</b></li>
        </ol>
        <p class="how_note">Kein fester Zeitplan. Benachrichtigungen kommen automatisch, prüfe auch deinen Spam-Ordner.</p>
    </div>
    <div class="aside_card" v-if="step_index === 0">
        <b>Schon eine Anfrage gesendet?</b>
        <input type="text" name="order_hash" id="order_hash" @keydown.enter.prevent="checkOrder" maxlength="8" v-model="orderHash" placeholder="Anfragenummer #A1B2C3D4" aria-label="Anfragenummer #A1B2C3D4" />
        <VPButton theme="alt" type="button" text="Status prüfen" :disabled="orderHash.length != 8" @click="checkOrder" />
    </div>
</aside>
</div>
