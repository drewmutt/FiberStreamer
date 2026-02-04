//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_CONTROLLERAPPLICATION_H
#define FIBERSTREAMER_CONTROLLERAPPLICATION_H


#include <unordered_map>
#include "Application.h"
#include "mesh/MacAddress.h"
#include "mesh/MeshManager.h"
#include "SensorMessage.h"


class ControllerApplication: public Application
{
    public:
        ControllerApplication();
    public:
        void setup() override;
        void loop() override;
        void handleException(std::runtime_error error) override;
        MeshManager *meshManager = new MeshManager();
        std::unordered_map<std::string, SensorMessage> lastMessagesByProperty;
};


#endif //FIBERSTREAMER_CONTROLLERAPPLICATION_H
