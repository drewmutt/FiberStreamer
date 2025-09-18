//
// Created by Andrew Simmons on 8/18/25.
//
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SharpMem.h>
#include "Timer.h"
#include "ControllerApplication.h"
#include "SensorMessage.h"
#include <Wire.h>

#include "HT16K33.h"

//HT16K33 seg(0x71);



#define SHARP_SCK  19
#define SHARP_MOSI 18
#define SHARP_SS   23

#define DISPLAY_REFRESH_MSEC 500

static ControllerApplication* gApplication = nullptr;
Adafruit_SharpMem display(SHARP_SCK, SHARP_MOSI, SHARP_SS, 400, 240);
void updateDisplay(Timer::TriggerData triggerData);
Timer *displayRefreshTimer = new Timer(DISPLAY_REFRESH_MSEC, updateDisplay);



void onDataReceived(MeshManager::MessageData data)
{
    Serial.println("Data received!");

    COPY_MESSAGE_TO_CUSTOM(SensorMessage, data, sensorMessage);

    const Unit &unit = Unit::getUnitFromUnitType(sensorMessage.unitType);
    String key = String(sensorMessage.propertyName) + String(unit.getShortSuffix());
    const std::basic_string<char> &keyString = std::string(key.c_str());
    Serial.println("     From: "+MeshManager::macAddressToString(data.fromMacAddress));
    Serial.println("      Len: "+String(data.dataLength));
    Serial.println("Prop Name: "+String(sensorMessage.propertyName));
    Serial.println(" Prop Val: "+String(sensorMessage.propertyValue));
    Serial.println("Prop Unit: "+String(unit.getLongSuffix()));
    Serial.println("      Key: "+key);



    gApplication->lastMessagesByProperty[keyString] = sensorMessage;
}

void ControllerApplication::setup()
{
    Serial.begin(9600);
    delay(1000);
/*
    Wire.begin();
    Wire.setClock(100000);
    seg.begin();

    seg.displayOn();
    seg.setDigits(4);

    seg.displayTest(100);
    seg.displayOff();
    delay(1000);
    seg.displayOn();

    seg.displayInt(12);
*/

    Serial.println("==Controller==");

    meshManager->startESPNow();
    const MacAddress &address = meshManager->getSelfMacAddress();
    Serial.println("MAC:"+ MeshManager::macAddressToCArrayInitString(address));

    meshManager->setOnDataReceivedFunction(onDataReceived);
    // start & clear the display
    display.begin();
    display.clearDisplay();
}

void ControllerApplication::loop()
{
    displayRefreshTimer->update();
}

void updateDisplay(Timer::TriggerData triggerData)
{
    Serial.println("Updating display!");
    display.clearDisplay();
    display.setTextSize(3);
    display.setTextColor(0);
    display.setCursor(0,0);
    for (const auto& kv : gApplication->lastMessagesByProperty)
    {
        const SensorMessage &sensorMessage = kv.second;
        Unit unit = Unit::getUnitFromUnitType(sensorMessage.unitType);
        double value = sensorMessage.propertyValue;
        if(unit.getUnitType() == Unit::Unit_TempC)
        {
            value = Unit::convertCToF(sensorMessage.propertyValue);
            unit = Unit::UNIT_TEMP_F;
        }

        display.println(String(sensorMessage.propertyName) + ": " + String(value) + String(unit.getShortSuffix()));
    }

    display.refresh();
}

void ControllerApplication::handleException(std::runtime_error error)
{
    Serial.println("Exception: "+ String(error.what()));
}

ControllerApplication::ControllerApplication()
{
    gApplication=this;
}
