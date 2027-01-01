
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------------- PIN CONFIGURATION ----------------

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ---------------- WIFI CONFIGURATION ----------------

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ---------------- MQTT CONFIGURATION ----------------

const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC =
    "college/iot/environment/your_unique_id";

// ---------------- NETWORK OBJECTS ----------------

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ---------------- TIMING ----------------

const unsigned long SENSOR_INTERVAL = 5000;
const unsigned long WIFI_RETRY_INTERVAL = 5000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;
const unsigned long PUBLISH_INTERVAL = 500;

// ---------------- OFFLINE BUFFER ----------------

const int BUFFER_SIZE = 20;

struct SensorReading {
  unsigned long id;
  float temperature;
  float humidity;
  unsigned long uptime;
};

SensorReading bufferData[BUFFER_SIZE];

int head = 0;
int tail = 0;
int count = 0;

unsigned long readingID = 0;

unsigned long lastSensorRead = 0;
unsigned long lastWiFiRetry = 0;
unsigned long lastMQTTRetry = 0;
unsigned long lastPublish = 0;

// ---------------- BUFFER FUNCTIONS ----------------

void addToBuffer(float temp, float hum) {

  SensorReading reading;

  reading.id = ++readingID;
  reading.temperature = temp;
  reading.humidity = hum;
  reading.uptime = millis();

  // If buffer is full, discard the oldest reading.
  if (count == BUFFER_SIZE) {

    Serial.println("Buffer full! Oldest reading discarded.");

    head = (head + 1) % BUFFER_SIZE;
    count--;
  }

  bufferData[tail] = reading;

  tail = (tail + 1) % BUFFER_SIZE;
  count++;

  Serial.print("Reading stored. Buffer size: ");
  Serial.println(count);
}

// ---------------- WIFI FUNCTIONS ----------------

void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  Serial.println("Connecting to WiFi...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void maintainWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  unsigned long now = millis();

  if (now - lastWiFiRetry >= WIFI_RETRY_INTERVAL) {

    lastWiFiRetry = now;

    Serial.println("WiFi disconnected. Reconnecting...");

    WiFi.reconnect();
  }
}

// ---------------- MQTT FUNCTIONS ----------------

void maintainMQTT() {

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (mqtt.connected()) {
    return;
  }

  unsigned long now = millis();

  if (now - lastMQTTRetry >= MQTT_RETRY_INTERVAL) {

    lastMQTTRetry = now;

    Serial.println("Connecting to MQTT...");

    String clientID = "ESP32-IOT-";

    clientID += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientID.c_str())) {

      Serial.println("MQTT connected!");

    } else {

      Serial.print("MQTT connection failed. State: ");

      Serial.println(mqtt.state());
    }
  }
}

// ---------------- SENSOR READING ----------------

void readSensor() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("Sensor reading failed!");

    return;
  }

  Serial.println("----------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Add every valid reading to the queue.
  // This allows consistent handling of online
  // and offline readings.

  addToBuffer(temperature, humidity);
}

// ---------------- MQTT PUBLISH ----------------

void publishBufferedData() {

  if (!mqtt.connected()) {
    return;
  }

  if (count == 0) {
    return;
  }

  unsigned long now = millis();

  if (now - lastPublish < PUBLISH_INTERVAL) {
    return;
  }

  lastPublish = now;

  SensorReading reading = bufferData[head];

  char payload[180];

  snprintf(
    payload,
    sizeof(payload),
    "{\"id\":%lu,\"temperature\":%.2f,"
    "\"humidity\":%.2f,\"uptime_ms\":%lu}",
    reading.id,
    reading.temperature,
    reading.humidity,
    reading.uptime
  );

  Serial.print("Publishing: ");
  Serial.println(payload);

  bool success = mqtt.publish(MQTT_TOPIC, payload);

  if (success) {

    Serial.println("MQTT publish accepted!");

    // Remove the reading only after successful
    // MQTT client publish operation.

    head = (head + 1) % BUFFER_SIZE;

    count--;

    Serial.print("Remaining buffered readings: ");
    Serial.println(count);

  } else {

    Serial.println("Publish failed. Reading retained.");

    // Keep the reading for the next attempt.
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("ESP32 IoT Monitoring System");

  dht.begin();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);

  connectWiFi();
}

// ---------------- MAIN LOOP ----------------

void loop() {

  maintainWiFi();

  maintainMQTT();

  if (mqtt.connected()) {
    mqtt.loop();
  }

  unsigned long now = millis();

  // Read sensor at fixed intervals.
  if (now - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = now;

    readSensor();
  }

  // Send stored readings whenever possible.
  publishBufferedData();
}
