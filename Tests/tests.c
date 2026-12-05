
#include <stdio.h>
#include <string.h>

#include "tests.h"
#include "../ECU/ecu.h"
#include "../DTC/dtc.h"
#include "../Communication/can.h"
#include "../Communication/isotp.h"
#include "../Diagnostics/diagnostics.h"
#include "../JSON/json.h"

/* Test counters */
int total_tests = 0;
int passed_tests = 0;
int failed_tests = 0;

/* Record individual test result */
void test_result(const char *test_name, int condition)
{
    if (test_name == NULL)
        return;

    total_tests++;

    if (condition)
    {
        passed_tests++;
        printf("[PASS] %s\n", test_name);
    }
    else
    {
        failed_tests++;
        printf("[FAIL] %s\n", test_name);
    }
}

/* Execute final test suite */
void run_final_tests(void)
{
    ECU ecu;
    CANFrame frame;
    IsoTpReceiver receiver;
    DiagnosticRequest request;
    FILE *fp;

    printf("\n===== AUTODIAGX TEST SUITE =====\n");

    total_tests = 0;
    passed_tests = 0;
    failed_tests = 0;

    /* Test 1: ECU initialization */
    ecu_init(&ecu);

    test_result("ECU initialization",
                ecu.diagnostic_session.session == 0x01);

    /* Test 2: Normal sensor validation */
    ecu.sensors.coolant = 90.0f;
    ecu.sensors.oil_pressure = 2.5f;
    ecu.sensors.battery = 12.6f;

    test_result("Normal sensor validation",
                validate_sensors(&ecu.sensors));

    /* Test 3: Invalid sensor validation */
    ecu.sensors.coolant = 200.0f;

    test_result("Invalid sensor validation",
                !validate_sensors(&ecu.sensors));

    ecu.sensors.coolant = 90.0f;

    /* Test 4: DTC creation */
    update_dtc(&ecu, "P0217",
               "Engine Overtemperature", 1);

    test_result("DTC creation",
                ecu.dtc_count == 1);

    /* Test 5: DTC confirmation */
    update_dtc(&ecu, "P0217",
               "Engine Overtemperature", 1);

    test_result("DTC confirmation",
                ecu.dtcs[0].confirmed == 1);

    /* Test 6: DTC recovery */
    update_dtc(&ecu, "P0217",
               "Engine Overtemperature", 0);

    test_result("DTC recovery",
                ecu.dtcs[0].status == DTC_INACTIVE);

    /* Test 7: Intermittent fault detection */
    update_dtc(&ecu, "P0217",
               "Engine Overtemperature", 1);

    test_result("Intermittent fault detection",
                ecu.dtcs[0].intermittent == 1);

    /* Test 8: DTC memory clearing */
    clear_dtc_memory(&ecu);

    test_result("DTC memory clearing",
                ecu.dtc_count == 0);

    /* Test 9: Valid CAN frame */
    memset(&frame, 0, sizeof(frame));
    frame.id = 0x100;
    frame.dlc = 8;

    test_result("Valid CAN frame",
                validate_can(&frame));

    /* Test 10: Invalid CAN identifier */
    frame.id = 0x800;

    test_result("Invalid CAN identifier",
                !validate_can(&frame));

    /* Test 11: ISO-TP reassembly */
    isotp_init(&receiver);

    memset(&frame, 0, sizeof(frame));
    frame.id = 0x700;
    frame.dlc = 8;

    /* First Frame: 10-byte message */
    frame.data[0] = 0x10;
    frame.data[1] = 0x0A;

    frame.data[2] = 'A';
    frame.data[3] = 'B';
    frame.data[4] = 'C';
    frame.data[5] = 'D';
    frame.data[6] = 'E';
    frame.data[7] = 'F';

    isotp_receive(&receiver, &frame);

    /* Consecutive Frame */
    memset(frame.data, 0, sizeof(frame.data));

    frame.data[0] = 0x21;
    frame.data[1] = 'G';
    frame.data[2] = 'H';
    frame.data[3] = 'I';
    frame.data[4] = 'J';

    test_result("ISO-TP message reassembly",
                isotp_receive(&receiver, &frame) == 1 &&
                receiver.received_length == 10);

    /* Test 12: Security access */
    ecu_init(&ecu);

    request.sid = SID_SECURITY;
    request.subfunction = 0x01;
    request.parameter = 0;
    request.length = 1;

    service_security(&ecu, &request);

    request.subfunction = 0x02;
    request.parameter = calculate_key(0x1234);

    service_security(&ecu, &request);

    test_result("Security access unlock",
                ecu.security.unlocked == 1);

    /* Test 13: JSON export */
    ecu.sensors.coolant = 90.0f;
    ecu.sensors.oil_pressure = 2.5f;
    ecu.sensors.battery = 12.6f;

    test_result("JSON export",
                export_json(&ecu) == 1);

    /* Test 14: JSON file existence */
    fp = fopen("autodiagx_snapshot.json", "r");

    test_result("JSON file existence",
                fp != NULL);

    if (fp != NULL)
        fclose(fp);

    /* Summary */
    printf("\n===== TEST SUMMARY =====\n");
    printf("Total tests : %d\n", total_tests);
    printf("Passed      : %d\n", passed_tests);
    printf("Failed      : %d\n", failed_tests);

    if (failed_tests == 0)
        printf("RESULT: ALL TESTS PASSED\n");
    else
        printf("RESULT: TESTS FAILED\n");
}
