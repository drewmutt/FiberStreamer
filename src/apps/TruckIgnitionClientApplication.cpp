//
// Created by Andrew Simmons on 8/20/25.
//

#include "TruckIgnitionClientApplication.h"
#include "data-connectors/INA260PowerSensorDataConnector.h"

TruckIgnitionClientApplication::TruckIgnitionClientApplication()
{
    gClientApplication = this;
}

void TruckIgnitionClientApplication::setup()
{
    ClientApplication::setup();
    dataProperties.push_back(new DataProperty("Truck-Ignition", new INA260PowerSensorDataConnector(INA260PowerSensorDataConnector::Voltage)));
    dataProperties.push_back(new DataProperty("Truck-Ignition", new INA260PowerSensorDataConnector(INA260PowerSensorDataConnector::Amperage)));

    this->createAndScheduleTimer(2000, getReadings);
}
