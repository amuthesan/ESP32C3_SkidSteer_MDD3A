#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include "index_html.h"

// WiFi Credentials
const char* ssid = "AKR Home";
const char* password = "brandy78755862";

WebServer server(80);
Preferences preferences;

// Rover Configuration Structure
struct ChannelConfig {
  int minVal;
  int maxVal;
};

struct RoverConfig {
  ChannelConfig channels[16];
  int steeringChannel;
  int throttleChannel;
  bool steeringInverted;
  bool throttleInverted;
  bool leftMotorInverted;
  bool rightMotorInverted;
};
RoverConfig config;

// --- Pinout Definition for Seeed Studio XIAO ESP32-C3 ---
// Cytron MDD3A Motor Controller
#define M1_PWM_A  D0  // GPIO 2
#define M1_PWM_B  D1  // GPIO 3
#define M2_PWM_A  D2  // GPIO 4
#define M2_PWM_B  D3  // GPIO 5

// SBUS Receiver
#define SBUS_RX_PIN D4  // GPIO 6
#include "sbus.h"

// SBUS Rx Object (UART1, RX pin, TX pin unused, invert=true)
bfs::SbusRx sbus_rx(&Serial1, SBUS_RX_PIN, -1, true);

// SBUS Processing Variables
uint16_t rcChannels[16];
bool rcFailsafe = false;
unsigned long lastSbusTime = 0;

void setMotor1(int speed) {
  if (speed > 0) {
    analogWrite(M1_PWM_A, speed);
    analogWrite(M1_PWM_B, 0);
  } else if (speed < 0) {
    analogWrite(M1_PWM_A, 0);
    analogWrite(M1_PWM_B, -speed);
  } else {
    analogWrite(M1_PWM_A, 0);
    analogWrite(M1_PWM_B, 0);
  }
}

void setMotor2(int speed) {
  if (speed > 0) {
    analogWrite(M2_PWM_A, speed);
    analogWrite(M2_PWM_B, 0);
  } else if (speed < 0) {
    analogWrite(M2_PWM_A, 0);
    analogWrite(M2_PWM_B, -speed);
  } else {
    analogWrite(M2_PWM_A, 0);
    analogWrite(M2_PWM_B, 0);
  }
}



void saveConfigToNVS() {
  preferences.begin("rover_v2", false);
  for(int i=0; i<16; i++) {
    String prefix = "ch" + String(i);
    preferences.putInt((prefix + "_min").c_str(), config.channels[i].minVal);
    preferences.putInt((prefix + "_max").c_str(), config.channels[i].maxVal);
  }
  preferences.putInt("str_ch", config.steeringChannel);
  preferences.putInt("thr_ch", config.throttleChannel);
  preferences.putBool("str_inv", config.steeringInverted);
  preferences.putBool("thr_inv", config.throttleInverted);
  preferences.putBool("lm_inv", config.leftMotorInverted);
  preferences.putBool("rm_inv", config.rightMotorInverted);
  preferences.end();
}

void loadConfigFromNVS() {
  preferences.begin("rover_v2", true);
  for(int i=0; i<16; i++) {
    String prefix = "ch" + String(i);
    config.channels[i].minVal = preferences.getInt((prefix + "_min").c_str(), 200);
    config.channels[i].maxVal = preferences.getInt((prefix + "_max").c_str(), 1800);
  }
  config.steeringChannel = preferences.getInt("str_ch", 0);
  config.throttleChannel = preferences.getInt("thr_ch", 1);
  config.steeringInverted = preferences.getBool("str_inv", false);
  config.throttleInverted = preferences.getBool("thr_inv", false);
  config.leftMotorInverted = preferences.getBool("lm_inv", false);
  config.rightMotorInverted = preferences.getBool("rm_inv", false);
  preferences.end();
}

void resetConfigNVS() {
  preferences.begin("rover_v2", false);
  preferences.clear();
  preferences.end();
  loadConfigFromNVS();
}

void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleGetSbus() {
  JsonDocument doc;
  JsonArray sbusArray = doc["sbus"].to<JsonArray>();
  for(int i=0; i<16; i++) {
    sbusArray.add(rcChannels[i]);
  }
  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleGetConfig() {
  JsonDocument doc;
  
  JsonArray configArray = doc["channels"].to<JsonArray>();
  for(int i=0; i<16; i++) {
    JsonObject chSettings = configArray.add<JsonObject>();
    chSettings["min"] = config.channels[i].minVal;
    chSettings["max"] = config.channels[i].maxVal;
  }
  doc["steeringChannel"] = config.steeringChannel;
  doc["throttleChannel"] = config.throttleChannel;
  doc["steeringInverted"] = config.steeringInverted;
  doc["throttleInverted"] = config.throttleInverted;
  doc["leftMotorInverted"] = config.leftMotorInverted;
  doc["rightMotorInverted"] = config.rightMotorInverted;

  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handlePostConfig() {
  if (server.hasArg("plain") == false) {
    server.send(400, "text/plain", "Body not received");
    return;
  }
  String body = server.arg("plain");
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body);
  
  if (err) {
    server.send(400, "text/plain", "Invalid JSON");
    return;
  }
  
  JsonArray configArray = doc["channels"];
  for(int i=0; i<16 && i<configArray.size(); i++) {
    config.channels[i].minVal = configArray[i]["min"] | 200;
    config.channels[i].maxVal = configArray[i]["max"] | 1800;
  }
  
  config.steeringChannel = doc["steeringChannel"] | 0;
  config.throttleChannel = doc["throttleChannel"] | 1;
  config.steeringInverted = doc["steeringInverted"] | false;
  config.throttleInverted = doc["throttleInverted"] | false;
  config.leftMotorInverted = doc["leftMotorInverted"] | false;
  config.rightMotorInverted = doc["rightMotorInverted"] | false;
  
  saveConfigToNVS();
  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

void handlePostReset() {
  resetConfigNVS();
  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

void setupWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/sbus", HTTP_GET, handleGetSbus);
  server.on("/api/config", HTTP_GET, handleGetConfig);
  server.on("/api/config", HTTP_POST, handlePostConfig);
  server.on("/api/reset", HTTP_POST, handlePostReset);
  server.begin();
}

void setup() {
  Serial.begin(115200);
  
  // Set up Motor Pins
  pinMode(M1_PWM_A, OUTPUT);
  pinMode(M1_PWM_B, OUTPUT);
  pinMode(M2_PWM_A, OUTPUT);
  pinMode(M2_PWM_B, OUTPUT);
  
  // Initialize MDD3A Stop state
  setMotor1(0);
  setMotor2(0);
  
  // Initialize natively mapped BFS SBUS library
  sbus_rx.Begin();
  
  Serial.println("Xiao ESP32-C3 Skid Steer Rover Initialized.");

  // Load config
  loadConfigFromNVS();

  // Connect to Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  // Wait up to 10 seconds for WiFi connection
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  if(WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected! IP address: ");
    Serial.println(WiFi.localIP());

    // Setup mDNS
    if (MDNS.begin("rover")) {
      Serial.println("MDNS responder started at http://rover.local");
    }

    // Setup Web Server
    setupWebServer();
  } else {
    Serial.println("\nFailed to connect to WiFi.");
  }
}

void loop() {
  if (sbus_rx.Read()) {
    bfs::SbusData data = sbus_rx.data();
    for (int i=0; i<16; i++) {
        rcChannels[i] = data.ch[i];
    }
    rcFailsafe = data.failsafe || data.lost_frame;
    lastSbusTime = millis();
  }
  
  // Handle web server requests
  server.handleClient();
  
  // Failsafe or connection lost (timeout 500ms)
  if (rcFailsafe || (millis() - lastSbusTime > 500)) {
    setMotor1(0);
    setMotor2(0);
    return;
  }
  
  int strCh = config.steeringChannel;
  int thrCh = config.throttleChannel;
  
  int steeringRangeMin = config.steeringInverted ? config.channels[strCh].maxVal : config.channels[strCh].minVal;
  int steeringRangeMax = config.steeringInverted ? config.channels[strCh].minVal : config.channels[strCh].maxVal;
  
  int throttleRangeMin = config.throttleInverted ? config.channels[thrCh].maxVal : config.channels[thrCh].minVal;
  int throttleRangeMax = config.throttleInverted ? config.channels[thrCh].minVal : config.channels[thrCh].maxVal;

  int steering = map(rcChannels[strCh], steeringRangeMin, steeringRangeMax, -255, 255);
  int throttle = map(rcChannels[thrCh], throttleRangeMin, throttleRangeMax, -255, 255);
  
  // Add some deadband to avoid motor creep when sticks are centered
  if (abs(throttle) < 20) throttle = 0;
  if (abs(steering) < 20) steering = 0;
  
  // Skid steer mixing
  int leftMotorSpeed = throttle + steering;
  int rightMotorSpeed = throttle - steering;
  
  if (config.leftMotorInverted) leftMotorSpeed = -leftMotorSpeed;
  if (config.rightMotorInverted) rightMotorSpeed = -rightMotorSpeed;
  
  // Constrain limits to 8-bit PWM
  leftMotorSpeed = constrain(leftMotorSpeed, -255, 255);
  rightMotorSpeed = constrain(rightMotorSpeed, -255, 255);
  
  setMotor1(leftMotorSpeed);
  setMotor2(rightMotorSpeed);
  
  delay(10); // Refresh loop slightly
}
