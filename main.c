
#include <stdio.h>

#include "autodiagx_types.h"
#include "ECU/ecu.h"
#include "DTC/dtc.h"
#include "Logger/logger.h"
#include "Diagnostics/diagnostics.h"
#include "Communication/can.h"
#include "Communication/isotp.h"
#include "JSON/json.h"
#include "Tests/tests.h"

int main(void)
{
    ECU ecu;
    DiagnosticRequest request;

    printf("\n");
    printf("====================================\n");
    printf("       AUTODIAGX ECU SIMULATOR\n");
    printf("====================================\n");

    /* Initialize ECU */
    ecu_init(&ecu);

    /* Configure simulated sensor readings */
    ecu.sensors.coolant = 125.0f;
    ecu.sensors.oil_pressure = 1.0f;
    ecu.sensors.battery = 11.2f;
    ecu.sensors.rpm = 3000;
    ecu.sensors.speed = 80;

    /* Perform diagnostic scans */
    printf("\nStarting ECU diagnostic scans...\n");

    scan_sensors(&ecu);
    scan_sensors(&ecu);

    /* Display diagnostic trouble codes */
    display_dtcs(&ecu);

    /* Read DTC service */
    request.sid = SID_READ;
    request.subfunction = 0;
    request.parameter = 0;
    request.length = 1;

    diagnostic_dispatcher(&ecu, &request);

    /* Request security seed */
    request.sid = SID_SECURITY;
    request.subfunction = 0x01;

    diagnostic_dispatcher(&ecu, &request);

    /* Send calculated security key */
    request.subfunction = 0x02;
    request.parameter = calculate_key(0x1234);

    diagnostic_dispatcher(&ecu, &request);

    /* Display event history */
    display_event_log(&ecu.log);

    /* Execute regression tests */
    run_final_tests();

    /* Export actual ECU data after tests */
    printf("\nExporting main ECU snapshot...\n");

    if (export_json(&ecu))
        printf("Main ECU snapshot exported successfully.\n");
    else
        printf("Main ECU snapshot export failed.\n");

    printf("\nAutoDiagX simulation completed.\n");

    return 0;
}
