#include <WiFi.h>
#include <WiFiClient.h>
#include <ESPmDNS.h>
#include <DHT.h>

String apiKey = "6X61SU10WVN8YVJW";  // Enter your ThingSpeak API key
const char *ssid = "bs4";
const char *password = "joel1810";
const char *server = "api.thingspeak.com";
const int port = 80;
const int ledPin = 5; // GPIO pin for the LED
const float maxHumidity = 65.0; // Maximum humidity threshold
DHT dht(26, DHT11);

void setup() {
  pinMode(5, OUTPUT);
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  float temperature = readDHTTemperature();
  float humidity = readDHTHumidity();

  sendToThingSpeak(temperature, humidity);

  // Check if temperature exceeds the threshold
  if (humidity >= maxHumidity) {
    // Turn off the LED
    digitalWrite(ledPin, LOW);
    Serial.println("LED OFF");
  } else {
    // Temperature is below the threshold, turn on the LED (if it was turned off)
    digitalWrite(ledPin, HIGH);
    Serial.println("LED ON");
  }

  // Add delay or other necessary logic here
  delay(2000);  // Update ThingSpeak every 2 seconds
}

void sendToThingSpeak(float temperature, float humidity) {
  WiFiClient client;

  String url = "/update?api_key=" + apiKey + "&field1=" + String(temperature) + "&field2=" + String(humidity);

  if (client.connect(server, port)) {
    Serial.println("Connected to ThingSpeak");
    client.print("GET " + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");
    delay(500);
    Serial.println("Data sent to ThingSpeak");
  } else {
    Serial.println("Connection to ThingSpeak failed");
  }

  client.stop();
}

float readDHTTemperature() {
  float t = dht.readTemperature();
  if (isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return -1;
  } else {
    Serial.println("Temperature: " + String(t) + " °C");
    return t;
  }
}

float readDHTHumidity() {
  float h = dht.readHumidity();
  if (isnan(h)) {
    Serial.println("Failed to read from DHT sensor!");
    return -1;
  } else {
    Serial.println("Humidity: " + String(h) + " %");
    return h;
  }
}
