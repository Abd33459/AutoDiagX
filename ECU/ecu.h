#ifndef ECU_H
#define ECU_H

#include "../autodiagx_types.h"

void ecu_init(ECU *ecu);

int validate_sensors(const SensorData *sensors);

void scan_sensors(ECU *ecu);

#endif
