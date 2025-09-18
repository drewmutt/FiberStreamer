//
// Created by Andrew Simmons on 8/20/25.
//

#include "DualTempSensorClientApplication.h"
#include "data-connectors/Max6675TempDataConnector.h"


#define PIN_THERMO_DO 16
#define PIN_THERMO_CS1 17
#define PIN_THERMO_CS2 19
#define PIN_THERMO_CLK 18

DualTempSensorClientApplication::DualTempSensorClientApplication()
{
    gClientApplication = this;
}

void DualTempSensorClientApplication::setup()
{
    ClientApplication::setup();
    dataProperties.push_back(new DataProperty("AC-CompIn", new Max6675TempDataConnector(PIN_THERMO_CLK, PIN_THERMO_CS1, PIN_THERMO_DO)));
    dataProperties.push_back(new DataProperty("AC-CompOut", new Max6675TempDataConnector(PIN_THERMO_CLK, PIN_THERMO_CS2, PIN_THERMO_DO)));

    this->createAndScheduleTimer(2000, getReadings);
}
