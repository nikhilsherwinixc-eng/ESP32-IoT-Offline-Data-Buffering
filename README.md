# ESP32-IoT-Offline-Data-Buffering

# ESP32 IoT Environmental Monitoring
## MQTT Communication with Offline Data Buffering

### Project Overview

This project implements an IoT-based environmental
monitoring system using ESP32 and DHT11.

The system measures temperature and humidity and
publishes sensor readings to an MQTT broker using
Wi-Fi.

When the Wi-Fi connection becomes unavailable,
the ESP32 temporarily stores sensor readings in a
local circular buffer.

After the network connection is restored, the ESP32
automatically reconnects to the MQTT broker and
publishes the stored readings.

### Objectives

- Read temperature and humidity using DHT11.
- Transmit sensor readings over Wi-Fi.
- Publish readings using MQTT.
- Detect network disconnections.
- Automatically reconnect to Wi-Fi and MQTT.
- Buffer sensor readings while offline.
- Transmit buffered readings after reconnection.

### Hardware Requirements

- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor
- Breadboard
- Jumper Wires
- USB Cable

### Software Requirements

- Arduino IDE
- ESP32 Board Package
- DHT Sensor Library
- Adafruit Unified Sensor Library
- PubSubClient Library
- MQTT Explorer

### Circuit Connections

| DHT11 | ESP32 |
|-------|-------|
| VCC   | 3.3V  |
| DATA  | GPIO 4 |
| GND   | GND   |

Refer to circuit/wiring-diagram.png.

### MQTT Configuration

Broker: broker.hivemq.com

Port: 1883

Protocol: MQTT

Topic: college/iot/environment/YOUR_UNIQUE_ID

### Working Principle

1. ESP32 initializes the DHT11 sensor.
2. ESP32 connects to Wi-Fi.
3. Sensor readings are collected every 5 seconds.
4. Readings are stored in a circular buffer.
5. If MQTT is connected, readings are published.
6. If Wi-Fi or MQTT disconnects, readings remain
   in the local buffer.
7. The ESP32 periodically attempts reconnection.
8. After reconnection, buffered readings are
   transmitted automatically.

### Offline Buffering

The system uses a fixed-size circular buffer
with a capacity of 20 readings.

Each reading contains:

- Sequence ID
- Temperature
- Humidity
- Device uptime

If the buffer becomes full, the oldest reading
is discarded to make room for a new reading.

The buffer is stored in RAM and does not survive
power loss or ESP32 restart.

### Installation

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install the required libraries.
4. Open src/main.ino.
5. Enter your Wi-Fi credentials.
6. Configure a unique MQTT topic.
7. Select the ESP32 board and COM port.
8. Upload the program.
9. Open Serial Monitor at 115200 baud.

### Testing

The project is tested under the following conditions:

1. Normal Wi-Fi operation.
2. Wi-Fi disconnection.
3. Offline sensor data buffering.
4. Automatic Wi-Fi reconnection.
5. MQTT reconnection.
6. Buffered data transmission.

### Evidence

Screenshots demonstrating MQTT communication,
offline buffering and successful reconnection
are available in the evidence directory.

### Limitations

- Buffer data is stored in RAM.
- Maximum buffer capacity is 20 readings.
- Oldest readings are discarded when full.
- MQTT QoS 0 does not guarantee end-to-end delivery.
- The public MQTT broker is intended for testing.

### Future Improvements

- Add persistent storage using ESP32 Preferences
  or SPIFFS.
- Implement MQTT QoS 1 and message acknowledgements.
- Add a web-based monitoring dashboard.
- Add additional environmental sensors.
- Add secure MQTT communication.

### Conclusion

The project successfully demonstrates an IoT
sensor monitoring system with wireless MQTT
communication, automatic network reconnection
and offline data buffering.

It provides a practical demonstration of
network failure handling in embedded IoT systems.

### Author

Name: YOUR NAME

Department: Electronics and Communication Engineering

College: SRM TRP Engineering College

Project: Task 03 - Network-Connected Device
