
#include <stdio.h>
#include <string.h>

#include "dtc.h"
#include "../Logger/logger.h"

/* Capture first freeze-frame snapshot */
void capture_freeze_frame(DTC *dtc,
                          const SensorData *sensors)
{
    if (dtc == NULL || sensors == NULL)
        return;

    if (dtc->freeze_frame_valid)
        return;

    dtc->freeze_frame.coolant = sensors->coolant;
    dtc->freeze_frame.oil_pressure = sensors->oil_pressure;
    dtc->freeze_frame.battery = sensors->battery;
    dtc->freeze_frame.rpm = sensors->rpm;
    dtc->freeze_frame.speed = sensors->speed;

    dtc->freeze_frame_valid = 1;
}

/* Update or create a diagnostic trouble code */
void update_dtc(ECU *ecu,
                const char *code,
                const char *description,
                int fault_present)
{
    unsigned int i;
    DTC *dtc = NULL;

    if (ecu == NULL || code == NULL || description == NULL)
        return;

    for (i = 0; i < ecu->dtc_count; i++)
    {
        if (strcmp(ecu->dtcs[i].code, code) == 0)
        {
            dtc = &ecu->dtcs[i];
            break;
        }
    }

    if (dtc == NULL && fault_present)
    {
        if (ecu->dtc_count >= MAX_DTC)
            return;

        dtc = &ecu->dtcs[ecu->dtc_count++];

        memset(dtc, 0, sizeof(DTC));

        strncpy(dtc->code, code, sizeof(dtc->code) - 1);
        strncpy(dtc->description, description,
                sizeof(dtc->description) - 1);

        dtc->status = DTC_INACTIVE;
    }

    if (dtc == NULL)
        return;

    if (fault_present)
    {
        dtc->occurrence_count++;
        dtc->consecutive_failures++;

        if (dtc->recovered_since_active)
            dtc->intermittent = 1;

        dtc->status = DTC_ACTIVE;

        if (dtc->consecutive_failures >= 2)
            dtc->confirmed = 1;

        capture_freeze_frame(dtc, &ecu->sensors);

        log_event(&ecu->log, dtc->code, "Fault detected");
    }
    else if (dtc->status == DTC_ACTIVE)
    {
        dtc->status = DTC_INACTIVE;
        dtc->consecutive_failures = 0;
        dtc->recovered_since_active = 1;

        log_event(&ecu->log, dtc->code, "Fault recovered");
    }
}

/* Display stored DTC records */
void display_dtcs(const ECU *ecu)
{
    unsigned int i;

    if (ecu == NULL)
        return;

    printf("\n===== DIAGNOSTIC TROUBLE CODES =====\n");

    if (ecu->dtc_count == 0)
    {
        printf("No DTC records found.\n");
        return;
    }

    for (i = 0; i < ecu->dtc_count; i++)
    {
        const DTC *dtc = &ecu->dtcs[i];

        printf("\nCode: %s\n", dtc->code);
        printf("Description: %s\n", dtc->description);
        printf("Status: %s\n",
               dtc->status == DTC_ACTIVE ? "ACTIVE" : "INACTIVE");
        printf("Occurrences: %u\n", dtc->occurrence_count);
        printf("Consecutive Failures: %u\n",
               dtc->consecutive_failures);
        printf("Confirmed: %s\n",
               dtc->confirmed ? "YES" : "NO");
        printf("Intermittent: %s\n",
               dtc->intermittent ? "YES" : "NO");
    }
}

/* Clear all stored DTC records */
void clear_dtc_memory(ECU *ecu)
{
    if (ecu == NULL)
        return;

    memset(ecu->dtcs, 0, sizeof(ecu->dtcs));
    ecu->dtc_count = 0;

    log_event(&ecu->log, "SYSTEM", "DTC memory cleared");

    printf("DTC memory cleared successfully.\n");
}

