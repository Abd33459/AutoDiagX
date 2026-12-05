
#ifndef DTC_H
#define DTC_H

#include "../autodiagx_types.h"

/* Freeze-frame capture */
void capture_freeze_frame(DTC *dtc,
                          const SensorData *sensors);

/* DTC management */
void update_dtc(ECU *ecu,
                const char *code,
                const char *description,
                int fault_present);

void display_dtcs(const ECU *ecu);

void clear_dtc_memory(ECU *ecu);

#endif

