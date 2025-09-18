//
// Created by Andrew Simmons on 8/20/25.
//

#ifndef FIBERSTREAMER_DUALTEMPSENSORCLIENTAPPLICATION_H
#define FIBERSTREAMER_DUALTEMPSENSORCLIENTAPPLICATION_H


#include "ClientApplication.h"

class DualTempSensorClientApplication: public ClientApplication
{
    public:
        DualTempSensorClientApplication();
        void setup() override;
};


#endif //FIBERSTREAMER_DUALTEMPSENSORCLIENTAPPLICATION_H
