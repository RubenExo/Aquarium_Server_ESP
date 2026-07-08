#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Comms/Commands.h>
#include <Server/server.h>
#include <Server/config_saving.h>
#include <env_reader.h>

#ifndef LED_PIN
#define LED_PIN 2
#endif

auto env = loadEnv(".env");

const char* ssid = env["SSID"].c_str();
const char* password = env["PASSWORD"].c_str();



// Set your Static IP address
IPAddress local_IP(10, 0, 0, 9);
IPAddress gateway(10, 0, 0, 2);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(105, 225 ,0, 1);   //optional

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

//@TODO: create a function that establishes connection with arduino board.

constexpr long utcOffsetInSeconds = 7200;
String header;

Preferences prefs;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds);

void setup() {
    // Serial port for debugging purposes
    Serial.begin(9600);

    // Mount LittleFS
    if (!LittleFS.begin()) {
        Serial.println("LittleFS mount failed");
        return;
    }

    // Open a file for reading
    File file = LittleFS.open("/text.txt", "r");
    if (!file) {
        Serial.println("Failed to open file");
        return;
    }

    // Read file contents
    while (file.available()) {
        Serial.write(file.read());
    }
    file.close();

    analogWrite(LED_PIN, 0);

    // // Configures static IP address
    // if (!WiFi.config(local_IP, gateway, subnet, primaryDNS)) {
    //     Serial.println("STA Failed to configure");
    // }

    // Connect to Wi-Fi
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi..");
    }

    // Print ESP Local IP Address
    Serial.println(WiFi.localIP());
    Serial.println(WiFi.subnetMask());
    Serial.println(WiFi.gatewayIP());

    // Get arduino handshake
    // while (!getHandshake(20000)) {
    //     Serial.println("Waiting for handshake...");
    //     delay(10);
    // }

    initServer();

    // Endpoints
    sliderEndpoint();
    toggleEndpoint();
    setTimeEndpoint();
    dualSliderEndpoint();
    setDelayEndpoint();
    setDualPowerEndpoint();

    // Start server
    server.begin();

    timeClient.begin();
    timeClient.update();

    setArduinoTime(timeClient.getHours(), timeClient.getMinutes(), timeClient.getSeconds());

    setTimeTrigger(getOnTime(), getOffTime());
}

unsigned long last_time = millis();

void loop() {
    //update arduino time every 2 minutes to prevent drift
    if ((millis() - last_time) > 1000* 60 *2) {
        timeClient.update();
        setArduinoTime(timeClient.getHours(), timeClient.getMinutes(), timeClient.getSeconds());
        last_time = millis();
    }
}

