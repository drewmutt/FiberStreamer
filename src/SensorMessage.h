//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_SENSORMESSAGE_H
#define FIBERSTREAMER_SENSORMESSAGE_H


#include "mesh/MeshManager.h"
#include "data-connectors/DataProperty.h"

#define SENSOR_MESSAGE_PROPERTY_NAME_SIZE 30
typedef struct SensorMessage: public Message
{
    char propertyName[SENSOR_MESSAGE_PROPERTY_NAME_SIZE] = {};
    double propertyValue = 0;
    Unit::UnitType unitType;
} SensorMessage;

class SensorMessageHelper
{
    public:
        static void updateAndSendDataProperties(std::vector<DataProperty *> dataProperties, MeshManager *meshManager, MeshNode *toMeshNode, unsigned long long delayMSec)
        {
            for (DataProperty *dataProperty: dataProperties)
            {
                double value = dataProperty->getValue();
                String propertyName = dataProperty->getPropertyName();
                SensorMessage sensorMessage;
                propertyName.toCharArray(sensorMessage.propertyName, SENSOR_MESSAGE_PROPERTY_NAME_SIZE);
                sensorMessage.propertyValue = value;
                sensorMessage.unitType = dataProperty->getUnit().getUnitType();

                #ifdef DEBUG_TO_SERIAL
                Serial.println("Prop name: " + String(sensorMessage.propertyName));
                Serial.println("Prop  val: " + String(value));
                Serial.println("       To: " + MeshManager::macAddressToString(toMeshNode->getMacAddress()));
                #endif
                meshManager->sendMessage(toMeshNode, sensorMessage);
                if(delayMSec > 0 && dataProperties.size() > 1)
                    delay(delayMSec);
            }
        }
};

#endif //FIBERSTREAMER_SENSORMESSAGE_H
