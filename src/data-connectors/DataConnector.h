//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_DATACONNECTOR_H
#define FIBERSTREAMER_DATACONNECTOR_H

#include <WString.h>
#include "units/Unit.h"

#define NAME_LENGTH 30

class DataConnector
{
    public:
        virtual double getValue() = 0;
        virtual Unit getUnit() = 0;

};


#endif //FIBERSTREAMER_DATACONNECTOR_H
