---
description: Complete documentation for the TC:BUS Serial ESPHome component, including setup, configuration, and usage details.
---

# TC:BUS Serial Component <Badge type="tip" text="tc_bus_serial" />
This component extends the [TC:BUS](./esphome-component) base component, enabling direct interaction over a serial connection.

## Configuration
| Option | Description | Required | Default |
| --- | --- | --- | --- |
| `uart_id` | ID of a [UART bus](https://esphome.io/components/uart) to use instead of the logger port. | No | Logger port |

::: warning
Only one component can read from the logger port. Remove `improv_serial` or set a `uart_id`, if you use both.
:::

## Protocol
Every message starts with `0x01` and ends with `0x04`. The first character of the payload is the type, followed by the telegram in hexadecimal notation with 1 to 4 digits (short) or 8 digits (long).

| Type | Direction | Description |
| --- | --- | --- |
| `$` | Doorman to computer | Telegram received from the bus or sent by Doorman itself |
| <code>&nbsp;</code> (space) | Doorman to computer | Confirmation of a telegram sent by the computer |
| <code>&nbsp;</code> (space) | Computer to Doorman | Send a telegram to the bus |

## Example YAML Configuration
This is an example configuration for the component in ESPHome:

```yaml
external_components:
  - source: github://azoninc/doorman@master
    components: [ tc_bus, tc_bus_serial ]

# TC:BUS configuration
tc_bus:
  rx_pin: GPIO9
  tx_pin: GPIO8
  
# TC:BUS Serial configuration
tc_bus_serial:
```

## Example Application

This Node.js example listens for a door call telegram and automatically opens the door when one is received.

::: code-group

```js [app.js]
const { SerialPort } = require('serialport');
const { RegexParser } = require('@serialport/parser-regex');

// Port-Name and Baudrate
const portName = 'COM11';
const baudRate = 115200;

// Initialize serial port
const port = new SerialPort({
  path: portName,
  baudRate: baudRate,
});

// Parser for serial messages
// Detect telegram between 0x01 and 0x04
const parser = port.pipe(
    new RegexParser({ regex: /\x01(.*?)\x04/ })
);

parser.on('data', (data) => {
    let type = data.substring(0, 1);
    let telegram = data.substring(1);
    
    if(type == '$') {
        // Telegrams received by the tc_bus base component
        console.log('Received telegram from TC:BUS: "' + telegram + '"');

        // Call from outdoor station 0 to serial number C30BA
        if(telegram == '0C30BA80') {
            // Open door
            sendTelegram("1100");
        }
    } else if(type == ' ') {
        // Telegrams sent by this application
        console.log('Sent telegram to TC:BUS: "' + telegram + '"');
    }
});

function sendTelegram(telegram) {
    // The telegram is prefixed with a space
    port.write(' ' + telegram + '');
}

port.on('error', (err) => {
  console.error('Error:', err.message);
});

port.on('open', () => {
  console.log(`Opened Serial Port: ${portName}`);
});
```
:::