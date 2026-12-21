# Industrial Sensor Monitoring and Alert System

A local IIoT demonstration: ESP32/DHT22 firmware or a deterministic Python simulator sends temperature and humidity via MQTT to Mosquitto. Node-RED validates messages, classifies threshold alerts, retains the last 100 readings in memory, and serves a browser dashboard with temperature trend and recent readings.

## Run without hardware
1. Install Docker Desktop (Compose v2), Python 3.10+ and optionally Node.js for tests.
2. Run `docker compose up -d` in this directory. Wait for Node-RED to start; check `docker compose logs` if needed.
3. Run `python -m pip install -r requirements.txt`, then `python simulate.py --count 24 --interval 2` (omit count for continuous telemetry).
4. Open http://localhost:1880/monitor. The Node-RED editor is at http://localhost:1880/ and JSON at http://localhost:1880/api/telemetry.
5. Every twelfth simulated reading is deliberately hot. Normal: temperature below 50°C and humidity below 80%; otherwise ALERT. These are illustrative thresholds, not industrial safety limits. A stale indicator appears after 15 seconds without telemetry.
6. Stop with `docker compose down`.

## Hardware option
Use ESP32 + DHT22, 3.3 V and common GND, data to GPIO 4 with a 10 kΩ pull-up to 3.3 V if the sensor module lacks one. In Arduino IDE install ESP32 board support, DHT sensor library (and Adafruit Unified Sensor) and PubSubClient. Copy `config.example.h` to `config.h`, fill in your Wi-Fi and broker host, and upload the sketch. For a physical device only, change the MQTT port binding in compose.yaml from 127.0.0.1 to the host LAN IP and restrict access with a firewall to the isolated lab network. Use the host LAN IP in MQTT_HOST. The default anonymous broker is for local demonstrations only; never expose it publicly. Do not commit config.h. For production use TLS, authentication, ACLs, persistence and proper industrial-rated sensors. The hardware sketch is provided for bench testing, not verified on a physical device.

## Data contract
Topic `factory/<device_id>/telemetry`; JSON fields `device_id`, `temperature_c`, `humidity_pct`, `timestamp` (ISO UTC). Simulator uses QoS 1; firmware uses QoS 0 (PubSubClient publish limitation). Invalid values are discarded. Alert status is included in the dashboard and Node-RED debug output; no external notification is sent. History is in memory and resets on restart.

## Tests
Run `node tests/validate.js` to exercise the exact Node-RED validation function, threshold boundaries and bounded history. Docker/ESP32 integration should be verified locally using the steps above.

## Architecture
ESP32 or Python simulator → MQTT broker → Node-RED validation and alert logic → HTTP API → live dashboard.

This repository is a generated reference implementation for portfolio practice. Simulator readings are synthetic; no real factory deployment or hardware test is claimed.
