//
// Created by ruben on 2025/12/27.
//

#ifndef INITSERVER_H
#define INITSERVER_H
#define LED_PIN 2

#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <Comms/Commands.h>

void initServer();
void sliderEndpoint();
void toggleEndpoint();
void setTimeEndpoint();
void dualSliderEndpoint();
void setDelayEndpoint();
void setDualPowerEndpoint();

#endif //INITSERVER_H
