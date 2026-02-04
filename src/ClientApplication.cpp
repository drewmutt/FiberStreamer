//
// Created by Andrew Simmons on 8/18/25.
//

#include "ClientApplication.h"
#include "data-connectors/Max6675TempDataConnector.h"

// Client {0x44, 0x1d, 0x64, 0xf7, 0x9e, 0x10}
#define PIN_BUILT_IN_LED 2
ClientApplication* gClientApplication = nullptr;

void getReadings(Timer::TriggerData triggerData)
{
    blinkFetchingData();

    Serial.println("Sending data!");
    SensorMessageHelper::updateAndSendDataProperties(gClientApplication->dataProperties, gClientApplication->meshManager, gClientApplication->controllerMeshNode, 1000);
    blinkSentData();
}

void blinkFetchingData()
{
    digitalWrite(PIN_BUILT_IN_LED, HIGH);
    delay(100);
    digitalWrite(PIN_BUILT_IN_LED, LOW);
    delay(50);
}

void blinkSentData()
{
    for (int i = 0; i < 3; i++)
    {
        digitalWrite(PIN_BUILT_IN_LED, HIGH);
        delay(50);
        digitalWrite(PIN_BUILT_IN_LED, LOW);
        delay(50);
    }
}


void ClientApplication::setup()
{
    pinMode(PIN_BUILT_IN_LED, OUTPUT);
    Serial.begin(9600);
    delay(1000);
    Serial.println("==Client==");

    meshManager->startESPNow();
    const MacAddress &address = meshManager->getSelfMacAddress();
    Serial.println("MAC:"+ MeshManager::macAddressToCArrayInitString(address));

    meshManager->addMeshNode(controllerMeshNode);
}


void ClientApplication::loop()
{

}

void ClientApplication::handleException(std::runtime_error error)
{

}

ClientApplication::ClientApplication()
{
    gClientApplication = this;
}
