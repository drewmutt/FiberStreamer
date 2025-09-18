//
// Created by Andrew Simmons on 8/18/25.
//

#ifndef FIBERSTREAMER_UNIT_H
#define FIBERSTREAMER_UNIT_H

#include <WString.h>

class Unit
{
    public:
        typedef enum UnitType
        {
            Unit_None,
            Unit_TempF,
            Unit_TempC,
            Unit_Voltage,
            Unit_Amperage,
            Unit_Wattage,
            Unit_Boolean,
        } UnitType;

        Unit(UnitType unitType, char shortSuffix, const String &longSuffix, unsigned short precision)
                : unitType(unitType), shortSuffix(shortSuffix), longSuffix(longSuffix), precision(precision)
        {}

        Unit(UnitType unitType, char shortSuffix, const String &longSuffix, const String &milliShortSuffix, const String &milliLongSuffix, unsigned short precision)
                : unitType(unitType), shortSuffix(shortSuffix), longSuffix(longSuffix), milliShortSuffix(milliShortSuffix), milliLongSuffix(milliLongSuffix), precision(precision)
        {
        }

        static const Unit UNIT_NONE;
        static const Unit UNIT_TEMP_F;
        static const Unit UNIT_TEMP_C;
        static const Unit UNIT_VOLTAGE;
        static const Unit UNIT_AMPERAGE;
        static const Unit UNIT_WATTAGE;
        static const Unit UNIT_BOOLEAN;

        UnitType getUnitType() const
        {
            return unitType;
        }

        static Unit getUnitFromUnitType(UnitType unitType)
        {
            switch(unitType)
            {
                case Unit_TempF: return UNIT_TEMP_F;
                case Unit_TempC: return UNIT_TEMP_C;
                case Unit_Voltage: return UNIT_VOLTAGE;
                case Unit_Amperage: return UNIT_AMPERAGE;
                case Unit_Wattage: return UNIT_WATTAGE;
                case Unit_Boolean: return UNIT_TEMP_C;
            }
            return UNIT_NONE;
        };
        char getShortSuffix() const { return shortSuffix;}
        const String &getLongSuffix() const {return longSuffix;}
        unsigned short getPrecision() const {return precision;}
        const String &getMilliShortSuffix() const { return milliShortSuffix; }
        const String &getMilliLongSuffix() const { return milliLongSuffix; }

        static double convertCToF(double c){ return (c * 9.0) / 5.0 + 32.0;}
        static double convertFToC(double f) {return (f - 32.0) * 5.0 / 9.0;}


    protected:
        UnitType unitType;
        char shortSuffix;
        String longSuffix;
        String milliShortSuffix;
        String milliLongSuffix;
        unsigned short precision = 0;
};


#endif //FIBERSTREAMER_UNIT_H
