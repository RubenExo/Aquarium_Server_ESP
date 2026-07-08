#include "config_saving.h"

extern Preferences prefs;

void saveTimes(const String& timeOn, const String& timeOff) {
    prefs.begin("light_configs", false);
    prefs.putString("timeOn", timeOn);
    prefs.putString("timeOff", timeOff);
    prefs.end();
}

String getOnTime() {
    prefs.begin("light_configs", true);
    String timeOn = prefs.getString("timeOn", "14:00");
    prefs.end();
    return timeOn;
}

String getOffTime() {
    prefs.begin("light_configs", true);
    String timeOff = prefs.getString("timeOff", "23:00");
    prefs.end();
    return timeOff;
}

void saveBrightness(const int brightness) {
    prefs.begin("light_configs", false);
    prefs.putInt("brightness", brightness);
    prefs.end();
}

int getBrightness() {
    prefs.begin("light_configs", true);
    int brightness = prefs.getInt("brightness", 255);
    prefs.end();
    return brightness;
}