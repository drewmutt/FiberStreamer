//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_MAX6675TEMPDATACONNECTOR_H
#define FIBERSTREAMER_MAX6675TEMPDATACONNECTOR_H


#include "max6675.h"
#include "DataConnector.h"

class Max6675TempDataConnector:public DataConnector
{

    public:
        Max6675TempDataConnector(uint8_t pinCLK, uint8_t pinCS, uint8_t pinDO)
                : thermocouple(pinCLK, pinCS, pinDO) {}


        double getValue() override
        {
            return thermocouple.readCelsius();
        }

        Unit getUnit() override
        {
            return Unit::UNIT_TEMP_C;
        }

    protected:
        MAX6675 thermocouple;
};


#endif //FIBERSTREAMER_MAX6675TEMPDATACONNECTOR_H
