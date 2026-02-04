//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_CLIENTAPPLICATION_H
#define FIBERSTREAMER_CLIENTAPPLICATION_H

#define DEBUG_TO_SERIAL true
#include <vector>
#include "Application.h"
#include "data-connectors/DataProperty.h"
#include "mesh/MeshManager.h"
#include "Timer.h"
#include "SensorMessage.h"

#define PIN_BUILT_IN_LED 2
void blinkFetchingData();
void blinkSentData();


class ClientApplication: public Application
{
    public:
        ClientApplication();
        void setup() override;
        void loop() override;
        void handleException(std::runtime_error error) override;
        std::vector<DataProperty *> dataProperties;
        MeshManager *meshManager = new MeshManager();
        MeshNode *controllerMeshNode = new MeshNode({0x44, 0x1d, 0x64, 0xf8, 0x01, 0x1c});
};
extern ClientApplication* gClientApplication;


void getReadings(Timer::TriggerData triggerData);

#endif //FIBERSTREAMER_CLIENTAPPLICATION_H
