#ifndef COMMANDS_H
#define COMMANDS_H

#include <Arduino.h>


bool getHandshake(unsigned long timeout_ms);
int timeToMinutes(const String &timeStr);
void setTimeTrigger(const String &timeOn, const String &timeOff);
void toggleLight();
void setBrightness(int brightness);
void setDualBrightness(int rightBrightness,int leftBrightness);
void setArduinoTime(int hours, int minutes, int seconds);
void sendCommand(const char* command, int param1 = -1, int param2 = -1, int param3 = -1);
void setDelayTrigger(int onDelay, int offDelay, int LR);
void dualToggleLight(boolean right, boolean left);
#endif //COMMANDS_H
