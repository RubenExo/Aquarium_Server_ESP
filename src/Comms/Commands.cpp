#include "Commands.h"


String buildCommand(const char commandChar) {

  static char commandBuffer[64] = {};
  static int index = 0;
  static bool receiving = false;

  if (commandChar == '*'){
    memset(commandBuffer, 0, sizeof(commandBuffer));
    commandBuffer[index] = '\0'; // null-terminate the string
    index = 0;
    receiving = true;
    return "";
  }

  if (commandChar == '\n' && index > 0 && commandBuffer[index-1] == '#') {
    commandBuffer[index-1] = '\0'; // null-terminate the string
    receiving = false;
    return String(commandBuffer).substring(0, index-1);
  }

  if (commandChar == '\n') {
    memset(commandBuffer, 0, sizeof(commandBuffer));
    receiving = false;
    index = 0;
    return "";
  }

  if (receiving == true && index < static_cast<int>(sizeof(commandBuffer) - 1)) {
    commandBuffer[index++] = commandChar;
    commandBuffer[index] = '\0'; // keep buffer safely null-terminated
  }

  return "";
}

String readSerial() {
  String command = "";

  while (Serial.available() > 0) {
    const char incomingChar = static_cast<char>(Serial.read());
    command = buildCommand(incomingChar);
    if (command != "") {
      Serial.println(command);
      return command;
    }
  }

  return command;
}

bool getHandshake(const unsigned long timeout_ms) {
  const unsigned long start_time = millis();

  sendCommand("HANDSHAKE");

  //buffer to check for handshake ack (same size as serial buffer)
  char handshakeBuffer[64] {""};
  String serialRx = readSerial();
  serialRx.toCharArray(handshakeBuffer, 64);

  while (strcmp(handshakeBuffer ,"HANDSHAKE_ACK") != 0) {
    delay(10);

    //update buffer
    serialRx = readSerial();
    serialRx.toCharArray(handshakeBuffer, 64);

    if ((millis() - start_time) > timeout_ms) {
      Serial.println("Handshake timed out");
      return false;
    }
  }

  return true;
}

//cannot send negative params at this stage
//maybe use booleans later on?
void sendCommand(const char* command, const int param1, const int param2, const int param3) {

  Serial.print("*");
  Serial.print(command);
  if (param1 != -1) {
    Serial.print(":");
    Serial.print(param1);
  }
  if (param2 != -1) {
    Serial.print(":");
    Serial.print(param2);
  }
  if (param3 != -1) {
    Serial.print(":");
    Serial.print(param3);
  }
  Serial.println("#");
}

int timeToMinutes(const String &timeStr) {

  //assume time will always be in format HH:MM
  const int hours = timeStr.substring(0, 2).toInt();
  const int minutes = timeStr.substring(3, 5).toInt();
  return hours * 60 + minutes;
}

void setTimeTrigger(const String &timeOn, const String &timeOff) {

  const int onMinutes = timeToMinutes(timeOn);
  const int offMinutes = timeToMinutes(timeOff);
  sendCommand("SET_TIMES", onMinutes, offMinutes);
}

void setDelayTrigger(const int onDelay, const int offDelay, const int LR) {
  sendCommand("SET_DELAYS", onDelay, offDelay, LR);
}

void toggleLight() {
  sendCommand("TOGGLE_DIM");
}

void setBrightness(const int brightness) {
  sendCommand("SET_DIM", brightness);
}

void setDualBrightness(const int rightBrightness, const int leftBrightness) {
  sendCommand("SET_DIM", rightBrightness, leftBrightness);
}

void setArduinoTime(const int hours, const int minutes, const int seconds) {
  sendCommand("UPDATE_TIME", hours, minutes, seconds);
}

void dualToggleLight(const boolean right, const boolean left) {
  sendCommand("TOGGLE_ADV", right ? 1 : 0, left ? 1 : 0);
}