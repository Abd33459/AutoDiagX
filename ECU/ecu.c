
#include <stdio.h>
#include <string.h>
#include "ecu.h"
#include "../DTC/dtc.h"

/* Initialize ECU */
void ecu_init(ECU *ecu)
{
    if (ecu == NULL)
        return;

    memset(ecu, 0, sizeof(ECU));

    ecu->sensors.coolant_temp = 90.0f;
    ecu->sensors.oil_pressure = 2.5f;
    ecu->sensors.battery_voltage = 12.6f;

    ecu->sensors.rpm = 0;
    ecu->sensors.speed = 0;

    ecu->sensors.status = SENSOR_NORMAL;

    ecu->session.session_type = 1;
    ecu->session.active = 1;
}

/* Validate sensor readings */
int validate_sensors(const SensorData *sensors)
{
    if (sensors == NULL)
        return 0;

    if (sensors->coolant_temp < -40.0f ||
        sensors->coolant_temp > 150.0f)
        return 0;

    if (sensors->oil_pressure < 0.0f ||
        sensors->oil_pressure > 10.0f)
        return 0;

    if (sensors->battery_voltage < 0.0f ||
        sensors->battery_voltage > 20.0f)
        return 0;

    if (sensors->rpm < 0 || sensors->rpm > 10000)
        return 0;

    if (sensors->speed < 0 || sensors->speed > 300)
        return 0;

    return 1;
}

/* Scan ECU sensors */
void scan_sensors(ECU *ecu)
{
    if (ecu == NULL)
        return;

    ecu->scan_count++;

    if (!validate_sensors(&ecu->sensors))
    {
        ecu->sensors.status = SENSOR_CRITICAL;
        return;
    }

    if (ecu->sensors.coolant_temp >= 120.0f ||
        ecu->sensors.oil_pressure <= 1.0f ||
        ecu->sensors.battery_voltage < 11.5f)
    {
        ecu->sensors.status = SENSOR_CRITICAL;
    }
    else if (ecu->sensors.coolant_temp >= 105.0f ||
             ecu->sensors.oil_pressure < 1.5f ||
             ecu->sensors.battery_voltage < 12.0f)
    {
        ecu->sensors.status = SENSOR_WARNING;
    }
    else
    {
        ecu->sensors.status = SENSOR_NORMAL;
    }
}

