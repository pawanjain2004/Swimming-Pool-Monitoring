# Swimming Pool Monitoring

A pool water monitor built with an Arduino Nano and an ESP32.

The Nano reads pH, ORP, turbidity, and temperature. It averages the last 8 readings of each sensor and sends one line to the ESP32. The ESP32 opens its own Wi-Fi network and serves a live dashboard that compares the water with the ranges a swimming pool should hold, then says whether it is reasonable to swim.

## What you need

- Arduino Nano
- ESP32 development board (the sketch targets ESP32 Dev Module)
- Industrial analog pH sensor (GND, 5V, OUT)
- Seeed Studio Grove ORP Sensor Kit Pro, HR-O (GND, VCC, CAL, SIG)
- Turbidity sensor module (VCC, OUT, GND)
- DS18B20 waterproof temperature probe
- 4.7 kΩ resistor for the DS18B20 data line
- 1 kΩ and 2 kΩ resistors for the Nano-to-ESP32 level shift
- USB cables for both boards

## Wiring

Power every sensor from the Nano **5V** and **GND** pins. Use the regulated 5V header, not VIN. Tie the Nano GND and the ESP32 GND together. Do not connect the Nano 5V pin to the ESP32 3.3V pin. Power each board from its own USB cable.

On this build the Nano 5V pin measured about **4.0 V**. That is enough for these sensors. `VOLTAGE` in the Nano sketch is set to `4.0` so the millivolt math matches that rail. If you measure a different voltage, change `VOLTAGE`.

### Sensors to the Arduino Nano

| Sensor | Sensor pin | Nano pin |
|---|---|---|
| pH | 5V | 5V |
| pH | GND | GND |
| pH | OUT | A0 |
| ORP | VCC | 5V |
| ORP | GND | GND |
| ORP | SIG | A1 |
| ORP | CAL | D4 |
| Turbidity | VCC | 5V |
| Turbidity | GND | GND |
| Turbidity | OUT | A2 |
| DS18B20 | VCC (usually red) | 5V |
| DS18B20 | GND (usually black) | GND |
| DS18B20 | DATA (usually yellow) | D2 |

Put a **4.7 kΩ resistor between D2 and 5V**. The DS18B20 will not read reliably without that pull-up.

Leave **D0** and **D1** free. Those are the USB serial pins.

### Nano to ESP32

The Nano output is about 4 V. An ESP32 input is only safe to 3.3 V, so the Nano transmit wire needs a divider. The ESP32 transmit wire does not.

| From | To |
|---|---|
| Nano D5 | 1 kΩ, then ESP32 GPIO 16 |
| ESP32 GPIO 16 | 2 kΩ, then GND |
| ESP32 GPIO 17 | Nano D6 |
| Nano GND | ESP32 GND |

GPIO 16 is the ESP32 receive pin (RX2). GPIO 17 is the ESP32 transmit pin (TX2). The link runs at 9600 baud.

## Sketches

| Folder | Upload to | Serial Monitor |
|---|---|---|
| `arduino_nano/arduino_nano.ino` | Arduino Nano | 9600 |
| `esp32/esp32.ino` | ESP32 Dev Module | 115200 |

The ESP32 page lives in `esp32/dashboard.h` and is included by `esp32.ino`.

### Nano libraries

Install these from the Arduino IDE Library Manager before uploading the Nano sketch:

- OneWire by Paul Stoffregen
- DallasTemperature by Miles Burton

The ESP32 sketch uses the Wi-Fi and WebServer libraries that come with the ESP32 board package.

### ORP startup

The ORP sketch follows the Seeed Studio sequence. CAL stays HIGH while the board captures a startup offset, then CAL goes LOW and that offset is subtracted. For the first few seconds the Nano only prints the offset. After that it prints and sends the averaged readings.

Seeed notes that this probe can take about 15 minutes in the liquid before the number settles. Keep the Grove board dry. Only the probe goes in the water.

`PH_OFFSET` at the top of the Nano sketch starts at `0.00`. Put the pH probe in pH 7 buffer, note the printed pH, and set `PH_OFFSET` to `7.00` minus that reading.

## Dashboard

After both sketches are running, join the ESP32 network and open the page:

| | |
|---|---|
| Wi-Fi name | PoolMonitor |
| Password | pool1234 |
| Page | http://192.168.4.1 |

The phone or laptop may say this network has no internet. Stay connected. The page is hosted on the ESP32.

Each sensor card shows the live value, the range pool water should be in, and a bar:

- Green band: target range
- Amber band: still acceptable
- White mark: the water right now

The top of the page turns the four readings into one swim check: **Good to swim**, **Swim with care**, or **Stay out for now**, with a 0–100 readiness score.

| Sensor | Should be | Still acceptable |
|---|---|---|
| pH | 7.2 – 7.6 | up to 7.8 |
| ORP (sanitizer) | 650 – 750 mV | up to 800 mV |
| Turbidity | under 1 NTU | under 5 NTU |
| Temperature | 26 – 28 °C | 24 – 30 °C |

Sanitizer below 650 mV, turbidity above 5 NTU, or a pH below 6.8 or above 8.2 keeps the verdict at **Stay out for now**.

These ranges are a live guide for a typical swimming pool, not a lab certificate.

## Data line

The Nano sends one comma-separated line about every 0.8 seconds, after the ORP offset is captured:

```text
DATA,<orp mV>,<pH>,<turbidity NTU>,<temp C>
```

Example:

```text
DATA,702,7.42,0.8,27.1
```

If the DS18B20 is not detected, the temperature field is `nan`. Each number is the average of the last 8 samples, so the dashboard does not jump on every reading.

The ESP32 exposes the latest sample at `http://192.168.4.1/data` as JSON. The page polls that address every 2 seconds. A reading older than 10 seconds is treated as offline.

## Project layout

```text
arduino_nano/arduino_nano.ino   Nano sensor sketch
esp32/esp32.ino                 ESP32 access point and web server
esp32/dashboard.h               Dashboard page served by the ESP32
```
