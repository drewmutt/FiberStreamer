#include "Unit.h"

const Unit Unit::UNIT_NONE(Unit_None, ' ', "", 0);
const Unit Unit::UNIT_TEMP_F(Unit_TempF, 'F', "deg F", 1);
const Unit Unit::UNIT_TEMP_C(Unit_TempC, 'C', "deg C", 1);
const Unit Unit::UNIT_VOLTAGE(Unit_Voltage, 'V', "volts", "mV", "millivolts", 2);
const Unit Unit::UNIT_AMPERAGE(Unit_Amperage, 'A', "amps", "mA", "milliamps", 2);
const Unit Unit::UNIT_WATTAGE(Unit_Amperage, 'W', "watts", "mW", "milliwatts", 2);
const Unit Unit::UNIT_BOOLEAN(Unit_Boolean, 'B', "boolean", 0);

