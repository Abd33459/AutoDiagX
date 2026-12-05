
#include <stdio.h>

#include "diagnostics.h"
#include "../DTC/dtc.h"

/* Function pointer type for diagnostic services */
typedef void (*DiagnosticService)(ECU *, DiagnosticRequest *);

/* Calculate security key */
unsigned int calculate_key(unsigned int seed)
{
    return seed ^ SECRET_KEY;
}

/* Validate security key */
int security_access(ECU *ecu, unsigned int key)
{
    SecurityAccess *security;

    if (ecu == NULL)
        return 0;

    security = &ecu->security;

    if (security->locked_out || !security->seed_valid)
        return 0;

    if (key == security->expected_key)
    {
        security->unlocked = 1;
        security->seed_valid = 0;
        security->failed_attempts = 0;

        printf("Security access GRANTED.\n");
        return 1;
    }

    security->failed_attempts++;

    printf("Invalid security key.\n");

    if (security->failed_attempts >= MAX_ATTEMPTS)
    {
        security->locked_out = 1;
        printf("Security access LOCKED OUT.\n");
    }

    return 0;
}

/* Read stored DTC records */
void service_read_dtc(ECU *ecu, DiagnosticRequest *request)
{
    if (ecu == NULL || request == NULL)
        return;

    if (request->sid != SID_READ)
        return;

    printf("\nUDS SERVICE: READ DTC INFORMATION\n");
    display_dtcs(ecu);
}

/* Clear stored DTC records */
void service_clear_dtc(ECU *ecu, DiagnosticRequest *request)
{
    if (ecu == NULL || request == NULL)
        return;

    if (request->sid != SID_CLEAR)
        return;

    if (!ecu->security.unlocked)
    {
        printf("Security access required to clear DTCs.\n");
        return;
    }

    clear_dtc_memory(ecu);
}

/* Simulated ECU reset */
void service_reset(ECU *ecu, DiagnosticRequest *request)
{
    if (ecu == NULL || request == NULL)
        return;

    if (request->sid != SID_RESET)
        return;

    if (!ecu->security.unlocked)
    {
        printf("Security access required for ECU reset.\n");
        return;
    }

    ecu->reset_count++;
    ecu->diagnostic_session.session = 0x01;
    ecu->security.unlocked = 0;
    ecu->security.seed_valid = 0;

    printf("ECU reset simulated successfully.\n");
    printf("Reset count: %u\n", ecu->reset_count);
}

/* Diagnostic session control */
void service_session(ECU *ecu, DiagnosticRequest *request)
{
    if (ecu == NULL || request == NULL)
        return;

    if (request->sid != SID_SESSION)
        return;

    ecu->diagnostic_session.session = request->subfunction;

    printf("Diagnostic session changed to: 0x%02X\n",
           ecu->diagnostic_session.session);
}

/* Security access service */
void service_security(ECU *ecu, DiagnosticRequest *request)
{
    SecurityAccess *security;

    if (ecu == NULL || request == NULL)
        return;

    if (request->sid != SID_SECURITY)
        return;

    security = &ecu->security;

    if (security->locked_out)
    {
        printf("Security access is locked out.\n");
        return;
    }

    /* Request seed */
    if (request->subfunction == 0x01)
    {
        security->seed = 0x1234;
        security->expected_key = calculate_key(security->seed);
        security->seed_valid = 1;
        security->unlocked = 0;

        printf("Security seed: 0x%04X\n", security->seed);
    }
    /* Send key */
    else if (request->subfunction == 0x02)
    {
        security_access(ecu, request->parameter);
    }
    else
    {
        printf("Unsupported security subfunction.\n");
    }
}

/* Diagnostic service table */
static const struct
{
    unsigned char sid;
    DiagnosticService handler;
} services[] =
{
    { SID_READ,     service_read_dtc },
    { SID_CLEAR,    service_clear_dtc },
    { SID_RESET,    service_reset },
    { SID_SESSION,  service_session },
    { SID_SECURITY, service_security }
};

/* Diagnostic request dispatcher */
void diagnostic_dispatcher(ECU *ecu,
                           DiagnosticRequest *request)
{
    unsigned int i;

    if (ecu == NULL || request == NULL)
        return;

    for (i = 0; i < sizeof(services) / sizeof(services[0]); i++)
    {
        if (services[i].sid == request->sid)
        {
            services[i].handler(ecu, request);
            return;
        }
    }

    printf("Unsupported diagnostic service: 0x%02X\n",
           request->sid);
}

