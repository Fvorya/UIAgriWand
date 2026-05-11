#pragma once
#include "Arduino.h"
#include "DataStorage.h"
#include "RTC_PCF85063.h"
#include "ui.h"
#include <ArduinoJson.h>
#include <HardwareSerial.h>

// Tanya Roja untuk pin ini
#define RX_PIN  44   // ganti
#define TX_PIN  43   // ganti

extern float sensor_temp;
extern float sensor_hum;
extern float sensor_ph;
extern float sensor_ec;
extern int sensor_n;
extern int sensor_p;
extern int sensor_k;
extern float gps_lat;
extern float gps_lng;
extern bool  gps_valid;

void ExtButton_Init();
void ExtButton_Loop();