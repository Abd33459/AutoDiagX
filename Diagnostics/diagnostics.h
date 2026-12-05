
#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "../autodiagx_types.h"

/* Security access */
unsigned int calculate_key(unsigned int seed);

int security_access(ECU *ecu, unsigned int key);

/* Diagnostic service handlers */
void service_read_dtc(ECU *ecu, DiagnosticRequest *request);
void service_clear_dtc(ECU *ecu, DiagnosticRequest *request);
void service_reset(ECU *ecu, DiagnosticRequest *request);
void service_session(ECU *ecu, DiagnosticRequest *request);
void service_security(ECU *ecu, DiagnosticRequest *request);

/* Diagnostic dispatcher */
void diagnostic_dispatcher(ECU *ecu,
                           DiagnosticRequest *request);

#endif

