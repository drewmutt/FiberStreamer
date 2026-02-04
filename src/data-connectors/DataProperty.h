//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_DATAPROPERTY_H
#define FIBERSTREAMER_DATAPROPERTY_H


#include <WString.h>
#include "DataConnector.h"

class DataProperty
{
    public:
        DataProperty(const String &propertyName, DataConnector *dataConnector)
                : propertyName(propertyName), dataConnector(dataConnector)
        {}


        double getValue()
        {
            return (double) dataConnector->getValue();
        }

        Unit getUnit()
        {
            return dataConnector->getUnit();
        }

        const String &getPropertyName() const
        {
            return propertyName;
        }

    private:
        String propertyName;
        DataConnector *dataConnector = nullptr;
};


#endif //FIBERSTREAMER_DATAPROPERTY_H
