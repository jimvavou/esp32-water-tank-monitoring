# ESP32 Water Tank Monitoring and Relay Control

A two-node ESP32 system for monitoring the water level of a tank and controlling two relays wirelessly.

The **sender** measures the distance between an ultrasonic sensor and the water surface. It transmits the measurement to the **receiver** through ESP-NOW and periodically connects to Wi-Fi to send the same measurement to Blynk. The **receiver** uses the received distance to control two relays according to predefined thresholds.

## System overview

```mermaid
flowchart LR
    A[Ultrasonic Sensor] --> B[ESP32 Sender]
    B -->|ESP-NOW distance message| C[ESP32 Receiver]
    B -->|Wi-Fi / Blynk V2| D[Blynk Cloud]
    C --> E[Relay 1]
    C --> F[Relay 2]
```

## Main features

- Ultrasonic water-level measurement
- Wireless ESP-NOW communication between two ESP32 boards
- Blynk cloud monitoring through virtual pin `V2`
- Automatic switching between ESP-NOW and Wi-Fi/Blynk operation
- Two-relay control based on the measured distance
- Serial Monitor messages for measurements, connection state, and relay state

## Repository structure

```text
esp32-water-tank-monitoring/
├── sender/
│   └── sender_esp32_blynk_ultrasonic/
│       └── sender_esp32_blynk_ultrasonic.ino
├── receiver/
│   └── receiver_esp32_dual_relay/
│       └── receiver_esp32_dual_relay.ino
├── docs/
│   └── SETUP.md
├── .gitignore
└── README.md
```

## Hardware

- 2 × ESP32 development boards
- 1 × ultrasonic distance sensor
- 1 × two-channel relay module
- Water tank or test container
- Jumper wires and suitable power supplies

> The sender sketch refers to a Lolin S3 Mini. Verify the selected Arduino IDE board profile before uploading.

## Pin mapping

### Sender

| Function | GPIO |
|---|---:|
| Ultrasonic trigger | 4 |
| Ultrasonic echo | 5 |

### Receiver

| Function | GPIO |
|---|---:|
| Relay input 1 | 4 |
| Relay input 2 | 5 |

The relay module is configured as **active LOW**:

- `LOW` → relay ON
- `HIGH` → relay OFF

## Relay control logic

| Received distance | Relay 1 | Relay 2 |
|---|---|---|
| Greater than `50 cm` | ON | OFF |
| Less than `10 cm` | OFF | ON |
| Between `10 cm` and `50 cm` | OFF | OFF |

The distance represents the space between the ultrasonic sensor and the water surface. Therefore, the relationship between distance and actual tank fill level depends on the sensor mounting height and tank dimensions.

## Communication behavior

The sender alternates between two modes:

1. **ESP-NOW mode** for 10 seconds, transmitting a text message in the form `Distance: XX.XX cm` to the receiver.
2. **Wi-Fi/Blynk mode** for 30 seconds, sending the distance value to Blynk virtual pin `V2`.

The receiver extracts the numeric distance from the ESP-NOW message and continuously applies the relay thresholds.

> Current-sketch behavior: before the first valid ESP-NOW measurement is received, `lastDistance` is `-1`. Because this is below `10 cm`, Relay 2 may be commanded ON by the main loop. This note documents the original code behavior; the sketch itself has not been modified.

## Software requirements

- Arduino IDE 2.x
- ESP32 board package by Espressif Systems
- Blynk library
- Built-in ESP32 libraries:
  - `WiFi.h`
  - `esp_now.h`

## Configuration

Before using the system on different hardware or networks, review the following values in the sender sketch:

- Receiver MAC address
- Wi-Fi SSID and password
- Blynk template ID, template name, and authentication token
- Ultrasonic sensor GPIO pins

Review the relay GPIO pins and distance thresholds in the receiver sketch.

## Upload order

1. Open the receiver sketch and upload it to the receiver ESP32.
2. Open the Serial Monitor at `115200 baud` and note the receiver MAC address.
3. Confirm that the sender's `peerAddress` matches that MAC address.
4. Upload the sender sketch to the sender ESP32.
5. Open both Serial Monitors and confirm successful ESP-NOW transmissions.
6. Confirm that the measurement appears on Blynk virtual pin `V2` during Wi-Fi mode.
7. Test the relay outputs safely before connecting a pump or other high-power load.

More detailed instructions are available in [`docs/SETUP.md`](docs/SETUP.md).

## Safety

- Do not power a pump or mains-voltage load directly from an ESP32 GPIO.
- Use a suitable relay module, electrical protection, and an isolated power arrangement.
- Disconnect power before changing wiring.
- For mains-voltage installations, use a qualified electrician.

## Credential warning

The sender sketch contains network and Blynk credentials as originally used in the project. Keep the repository **private** unless those credentials have been replaced or revoked. Publishing the repository publicly exposes every value stored in the source file and in its Git history.

## Project status

Academic / prototype implementation for water-tank monitoring and automatic relay control.
