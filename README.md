# IoT Temperature and Humidity Monitoring System

A beginner-friendly IoT project that reads temperature and relative humidity from a **DHT22 sensor** connected to an **ESP32**. It is designed to run in the **Wokwi online simulator**, so you do not need to buy a board or sensor.

The ESP32 simulation:
- Reads temperature in degrees Celsius.
- Reads relative humidity in percent.
- Prints the readings in the Serial Monitor.
- Publishes readings as JSON messages to a public MQTT test broker when the simulator's network connection is available.

> **Important:** This is a learning/demo project. The MQTT broker is public and unencrypted. Do not send personal, private, or sensitive information. Public test brokers may be unavailable or messages may be visible to other users.

## 1. Components

| Component | Purpose |
|---|---|
| ESP32 DevKit v1 (simulated) | Microcontroller with Wi-Fi |
| DHT22 (simulated) | Temperature and humidity sensor |
| Wokwi | Runs the circuit and code in a browser |
| MQTT test broker | Receives sensor readings over the internet |

## 2. Circuit connections

| ESP32 pin | DHT22 pin |
|---|---|
| 3V3 | VCC |
| GPIO 15 | SDA / DATA |
| GND | GND |

The DHT22's unused NC pin is left unconnected.

The circuit is described in `diagram.json`. When imported into Wokwi, it will render the ESP32 and DHT22 with these connections.

## 3. Run the project in Wokwi (no hardware)

1. Open [https://wokwi.com/](https://wokwi.com/).
2. Sign in if prompted, then create a new **ESP32** project.
3. Replace the starter sketch with the contents of `sketch.ino`.
4. Open the diagram editor and replace its contents with `diagram.json`.
5. Create or open `libraries.txt` and add the three library lines from this repository's `libraries.txt`.
6. Start the simulation using the green Play button.
7. Open the Serial Monitor and set its baud rate to **115200**.
8. Click the DHT22 sensor in the simulator to change its temperature and humidity values, then watch the Serial Monitor update.

Wokwi's simulated Wi-Fi network uses the SSID `Wokwi-GUEST` with an empty password. The sketch uses these settings.

## 4. MQTT messages

The sketch publishes to:
- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic: `demo/iot-temp-humidity/change-this-topic`

Example JSON payload:

```json
{"temperature_c":25.0,"humidity_percent":55.0}
```

Change `MQTT_TOPIC` in `sketch.ino` to a unique topic before testing, for example:
`demo/iot-temp-humidity/your-unique-random-name`

You can subscribe to that topic with an MQTT client that supports public brokers. Because this is a public test broker, use it only for non-sensitive demo data. MQTT delivery depends on Wokwi network access and broker availability; local Serial Monitor readings should still work if MQTT is offline.

## 5. How the code works

1. The ESP32 starts the DHT22 sensor.
2. It connects to Wokwi's simulated Wi-Fi.
3. It attempts to connect to the MQTT broker.
4. Every 10 seconds, it reads temperature and humidity.
5. It prints the readings and, if MQTT is connected, publishes them as JSON.

## 6. Project files

```text
IoT-Temperature-Humidity-Monitor/
├── sketch.ino
├── diagram.json
├── libraries.txt
├── README.md
└── .gitignore
```

## 7. Upload to GitHub

### Using the GitHub website

1. Sign in at [https://github.com/](https://github.com/).
2. Click **New repository**.
3. Name it `IoT-Temperature-Humidity-Monitor`.
4. Select **Public** (or Private if preferred).
5. Click **Create repository**.
6. Choose **Add file → Upload files**.
7. Upload `sketch.ino`, `diagram.json`, `libraries.txt`, `README.md`, and `.gitignore`.
8. Click **Commit changes**.

### Using Git (optional)

```bash
git init
git add .
git commit -m "Add ESP32 IoT temperature and humidity monitor"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/IoT-Temperature-Humidity-Monitor.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username.

## 8. Troubleshooting

- **No sensor values:** Confirm GPIO 15 connects to DHT22 SDA and the sensor's VCC/GND are connected correctly.
- **NaN / sensor read failed:** Stop and restart the simulation; check `diagram.json`.
- **Wi-Fi or MQTT fails:** The public broker or simulator network may be temporarily unavailable. Sensor readings should still appear locally in the Serial Monitor.
- **No Serial output:** Set the Serial Monitor baud rate to 115200.

## 9. Future improvements

- Add a live web dashboard.
- Store readings in a cloud database.
- Add alerts when temperature or humidity crosses a chosen threshold.
- Display readings on an OLED screen.

## Learning outcomes

This project demonstrates sensor interfacing, ESP32 programming, Wi-Fi connectivity, MQTT messaging, JSON data formatting, simulation, and basic GitHub project documentation.
