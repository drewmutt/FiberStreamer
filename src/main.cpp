#include "Application.h"
#include "ControllerApplication.h"
#include "ClientApplication.h"
#include "apps/TruckIgnitionClientApplication.h"

#ifdef IS_CLIENT
APP(TruckIgnitionClientApplication)
#else
APP(ControllerApplication)
#endif

/*
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SharpMem.h>
#include "max6675.h"
#include "Timer.h"

int thermoDO = 16;
int thermoCS = 17;
int thermoCS2 = 19;
int thermoCLK = 18;
#define SHARP_SCK  21
#define SHARP_MOSI 22
#define SHARP_SS   23

#define THERMO_DELAY_MSEC 500
MAX6675 Thermocouple1(thermoCLK, thermoCS, thermoDO);
MAX6675 Thermocouple2(thermoCLK, thermoCS2, thermoDO);

void getThermoReading(Timer::TriggerData triggerData);
Timer *thermoTimer =  new Timer(THERMO_DELAY_MSEC, getThermoReading);

#define DISPLAY_REFRESH_MSEC 500
Adafruit_SharpMem display(SHARP_SCK, SHARP_MOSI, SHARP_SS, 400, 240);
void updateDisplay(Timer::TriggerData triggerData);
Timer *displayRefreshTimer = new Timer(DISPLAY_REFRESH_MSEC, updateDisplay);

float lastTempReading1 = 0;
float lastTempReading2 = 0;
void setup() {
    Serial.begin(9600);

    Serial.println("MAX6675 test");
    // wait for MAX chip to stabilize
    delay(500);

    // start & clear the display
    display.begin();
    display.clearDisplay();
}

void getThermoReading(Timer::TriggerData triggerData) {
    Serial.print("F = ");
    lastTempReading1 = Thermocouple1.readFahrenheit();
    Serial.println(lastTempReading1);
    delay(500);
    lastTempReading2 = Thermocouple2.readFahrenheit();
    Serial.println(lastTempReading2);
}

void updateDisplay(Timer::TriggerData triggerData)
{
    display.clearDisplay();
    display.setTextSize(3);
    display.setTextColor(0);
    display.setCursor(0,0);
    display.println("1: " + String(lastTempReading1) + " F");
    display.println("2: " + String(lastTempReading2) + " F");
    display.refresh();
}

void loop() {
    thermoTimer->update();
    displayRefreshTimer->update();
}


//
//
//
//int minorHalfSize; // 1/2 of lesser of display width or height
//
//void testdrawchar();
//
//void loop(void)
//{
//    for(int i=0; i<4; i++) {
//        display.setRotation(i);
//        display.clearDisplay();
//        // text display tests
//        display.setTextSize(1);
//        display.setTextColor(BLACK);
//        display.setCursor(0,0);
//        display.println("Hello, world!");
//        display.setTextColor(WHITE, BLACK); // inverted text
//        display.println(3.141592);
//        display.setTextSize(2);
//        display.setTextColor(BLACK);
//        display.print("0x"); display.println(0xDEADBEEF, HEX);
//        // Screen must be refreshed at least once per second
//        for(int j=0; j<4; j++) {
//            display.refresh();
//            delay(500); // 1/2 sec delay
//        } // x4 = 2 second pause between rotations
//    }
//}
*/