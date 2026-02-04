//
// Created by Andrew Simmons on 8/20/25.
//

#ifndef FIBERSTREAMER_INA260POWERSENSORDATACONNECTOR_H
#define FIBERSTREAMER_INA260POWERSENSORDATACONNECTOR_H


#include "DataConnector.h"
#include <Adafruit_INA260.h>

class INA260PowerSensorDataConnector: public DataConnector
{

    public:
        typedef enum SensorDataType
        {
            Voltage,
            Amperage,
            Power
        } SensorDataType;
        static Adafruit_INA260 ina260;

        SensorDataType dataType;
        explicit INA260PowerSensorDataConnector(SensorDataType aDataType)
        {
            dataType = aDataType;
            if (!ina260.begin()) {
                throw std::runtime_error("Could not connect to INA260 :(");
            }

        }

        double getValue() override
        {
            switch(dataType)
            {
                case Voltage:return ina260.readBusVoltage() / 1000.0;
                case Amperage:return ina260.readCurrent() / 1000.0;
                case Power:return ina260.readPower() / 1000.0;
            }

            return 0;
        }

        Unit getUnit() override
        {
            switch(dataType)
            {
                case Voltage:return Unit::UNIT_VOLTAGE;
                case Amperage:return Unit::UNIT_AMPERAGE;
                case Power:return Unit::UNIT_WATTAGE;
            }

            return Unit::UNIT_NONE;
        }
};


#endif //FIBERSTREAMER_INA260POWERSENSORDATACONNECTOR_H
