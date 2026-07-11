#include "server.h"
#include "config_saving.h"

extern AsyncWebServer server;

int brightness = getBrightness();
int rightBrightness = getBrightness();
int leftBrightness = getBrightness();

String lightState = "OFF";
String leftState = "OFF";
String rightState = "OFF";
String onTime = getOnTime();
String offTime = getOffTime();

String processor(const String& var) {

  if (var == "SLIDERVALUE"){
    String value = String(brightness);
    return value;
  }
  if (var == "SLIDERVALUELEFT") {
    String value = String(leftBrightness);
    return value;
  }
  if (var == "SLIDERVALUERIGHT") {
    String value = String(rightBrightness);
    return value;
  }
  if (var == "LIGHTSTATE") {
    return lightState;
  }
  if (var == "POWERBUTTONSTATE") {
    if (lightState == "ON") {
      return "is-on";
    } else {
      return "is-off";
    }
  }
  if (var == "LEFTLIGHTSTATE") {
    if (leftState == "ON") {
      return "checked";
    }
    return "";
  }
  if (var == "RIGHTLIGHTSTATE") {
    if (leftState == "ON") {
      return "checked";
    }
    return "";
  }
  if (var == "ONTIME") {
    return onTime;
  }
  if (var == "OFFTIME") {
    return offTime;
  }
  return String();
}

void initServer() {
  // Serve static files from LittleFS
  server.serveStatic("/script.js", LittleFS, "/script.js", "application/javascript");

  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/index.html", String(), false, processor);
  });

  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(LittleFS, "/style.css", "text/css");
  });

  server.on("/settings-icon.svg", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(LittleFS, "/settings-icon.svg", "image/svg+xml");
  });

  server.on("/fish_tank.png", HTTP_GET, [](AsyncWebServerRequest *request){
      request->send(LittleFS, "/fish_tank.png", "image/png");
  });
}

void sliderEndpoint(){
    constexpr const char* PARAM_INPUT {"value"};

    // Send a GET request to <ESP_IP>/slider?value=<inputMessage>
    server.on("/slider", HTTP_GET, [] (AsyncWebServerRequest *request) {
      String inputMessage;
      // GET input1 value on <ESP_IP>/slider?value=<inputMessage>
      if (request->hasParam(PARAM_INPUT)) {
        inputMessage = request->getParam(PARAM_INPUT)->value();
        brightness = inputMessage.toInt();

        rightBrightness = brightness;
        leftBrightness = brightness;

        setBrightness(brightness);
        saveBrightness(brightness);
      }
      else {
        inputMessage = "No message sent";
      }
      // Serial.println(inputMessage);
      request->send(200, "text/plain", "OK");
    });
}

void dualSliderEndpoint() {

  constexpr const char* PARAM_NAME1 {"leftPWM"};
  constexpr const char* PARAM_NAME2 {"rightPWM"};

  server.on("/dualSlider", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage1;
    String inputMessage2;

  // GET input1 value on <ESP_IP>/dualSlider?rightPWM=<inputMessage1>&leftPWM=<inputMessage2>
    if (request->hasParam(PARAM_NAME1)) {
      inputMessage1 = request->getParam(PARAM_NAME1)->value();
      leftBrightness = inputMessage1.toInt();
    }
    else {
      Serial.println("param 1 not sent.");
    }

    if (request->hasParam(PARAM_NAME2)) {
      inputMessage2 = request->getParam(PARAM_NAME2)->value();
      rightBrightness = inputMessage2.toInt();
    }
    else {
      Serial.println("param 2 not sent.");
    }

    if (inputMessage1 != "" && inputMessage2 != "") {
        setDualBrightness(rightBrightness, leftBrightness);
    }

    // Serial.println("Right PWM: " + inputMessage1 + ", Left PWM: " + inputMessage2);
    request->send(200, "text/plain", "OK");
  });

}


void toggleEndpoint() {
  constexpr const char* PARAM_NAME {"mode"};

  server.on("/toggleLight", HTTP_GET, [] (AsyncWebServerRequest *request) {
      String inputMessage;

      // GET input1 value on <ESP_IP>/toggle_light?name=<inputMessage>
      if (request->hasParam(PARAM_NAME)) {
        inputMessage = request->getParam(PARAM_NAME)->value();
        lightState = {inputMessage == "on" ? "ON" : "OFF"};
        leftState = lightState;
        rightState = lightState;

        toggleLight();
      }
      else {
        inputMessage = "No message sent";
      }
      // Serial.println(inputMessage);
      request->send(200, "text/plain", "OK");
    });
}

void setTimeEndpoint() {
  constexpr const char* PARAM_NAME_ON {"onTime"};
  constexpr const char* PARAM_NAME_OFF {"offTime"};

  server.on("/saveTimes", HTTP_GET, [] (AsyncWebServerRequest *request) {
      String onVal;
      String offVal;

      // GET input1 value on <ESP_IP>/toggle_light?name=<inputMessage>
      if (request->hasParam(PARAM_NAME_ON)) {
        onVal = request->getParam(PARAM_NAME_ON)->value();
      } else {
        Serial.println("No on time message sent");
      }

      if (request->hasParam(PARAM_NAME_OFF)) {
        offVal = request->getParam(PARAM_NAME_OFF)->value();
      } else {
        Serial.println("No off time message sent");
      }

      if (offVal != "" && onVal != "") {
          setTimeTrigger(onVal, offVal);
          saveTimes(onVal, offVal);
      }
      // Serial.println(String("on: ") + onVal + " off: " + offVal);
      request->send(200, "text/plain", "OK");
  });
}

void setDelayEndpoint() {
  constexpr const char* PARAM_NAME1 {"onDelay"};
  constexpr const char* PARAM_NAME2 {"offDelay"};
  constexpr const char* PARAM_NAME3 {"LR"};

  server.on("/saveDelays", HTTP_GET, [] (AsyncWebServerRequest *request) {
      int onDelay = 0;
      int offDelay = 0;
      int LR = 0;
      bool paramsRxd = false;

      // GET input1 value on <ESP_IP>/setDelay?delay=<inputMessage>
      if (request->hasParam(PARAM_NAME1) && request->hasParam(PARAM_NAME2) && request->hasParam(PARAM_NAME3)) {
        onDelay = request->getParam(PARAM_NAME1)->value().toInt();
        offDelay = request->getParam(PARAM_NAME2)->value().toInt();
        LR = request->getParam(PARAM_NAME3)->value().toInt();
        paramsRxd = true;
      }
      else {
        Serial.println("One or more delay params not sent");
      }
      if (paramsRxd) {
          setDelayTrigger(onDelay, offDelay, LR);
      }
      request->send(200, "text/plain", "OK");
  });
}

void setDualPowerEndpoint() {
  constexpr const char* PARAM_NAME1 {"leftPower"};
  constexpr const char* PARAM_NAME2 {"rightPower"};

  server.on("/setDualPower", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String leftPowerStr = "";
    String rightPowerStr = "";
    bool leftPower = false;
    bool rightPower = false;

    if (request->hasParam(PARAM_NAME1)) {
      leftPowerStr = request->getParam(PARAM_NAME1)->value();
      leftPower = (leftPowerStr == "true");
      leftState = leftPower ? "ON" : "OFF";
    } else {
      Serial.println("Left power param not sent.");
    }

    if (request->hasParam(PARAM_NAME2)) {
      rightPowerStr = request->getParam(PARAM_NAME2)->value();
      rightPower = (rightPowerStr == "true");
      rightState = rightPower ? "ON" : "OFF";
    } else {
      Serial.println("Right power param not sent.");
    }

    if (leftPowerStr != "" && rightPowerStr != "") {
        dualToggleLight(leftPower, rightPower);

        // If both sides are on, set brightness to max and save
        if (leftPower > brightness && rightPower > brightness) {
            brightness = max(leftPower, rightPower);
            saveBrightness(brightness);
        } else if (leftPower < brightness && rightPower < brightness) {
            brightness = min(leftPower, rightPower);
            saveBrightness(brightness);
        }
    }

    request->send(200, "text/plain", "OK");
  });
}