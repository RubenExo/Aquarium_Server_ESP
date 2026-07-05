#ifndef CONFIG_SAVING_H
#define CONFIG_SAVING_H

#include <Preferences.h>

void saveTimes(const String& timeOn, const String& timeOff);
void saveBrightness(int brightness);
String getOnTime();
String getOffTime();
int getBrightness();


#endif //CONFIG_SAVING_H


