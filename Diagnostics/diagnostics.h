
#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "../autodiagx_types.h"

/* Security access */
unsigned int calculate_key(unsigned int seed);

int security_access(ECU *ecu,
                   unsigned int key);

/* Diagnostic service handlers */
void service_read_dtc(ECU *ecu);
void service_clear_dtc(ECU *ecu);
void service_reset(ECU *ecu);
void service_session(ECU *ecu);
void service_security(ECU *ecu);

/* Diagnostic request dispatcher */
void diagnostic_dispatcher(ECU *ecu,
                           DiagnosticRequest *request);

#endif

