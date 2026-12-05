
#include <stdio.h>
#include "json.h"

/* Export ECU data to dashboard-compatible JSON */
int export_json(const ECU *ecu)
{
    FILE *fp;
    unsigned int i;
    int first;

    if (ecu == NULL)
        return 0;

    fp = fopen("autodiagx_snapshot.json", "w");

    if (fp == NULL)
    {
        printf("ERROR: Unable to create JSON file.\n");
        return 0;
    }

    fprintf(fp, "{\n");
    fprintf(fp, "  \"scan_count\": %u,\n", ecu->scan_count);

    fprintf(fp, "  \"sensors\": {\n");
    fprintf(fp, "    \"coolant_temp_c\": %.2f,\n",
            ecu->sensors.coolant);
    fprintf(fp, "    \"oil_pressure_bar\": %.2f,\n",
            ecu->sensors.oil_pressure);
    fprintf(fp, "    \"battery_voltage_v\": %.2f,\n",
            ecu->sensors.battery);
    fprintf(fp, "    \"rpm\": %u,\n", ecu->sensors.rpm);
    fprintf(fp, "    \"speed\": %u\n", ecu->sensors.speed);
    fprintf(fp, "  },\n");

    fprintf(fp, "  \"dtcs\": [\n");

    for (i = 0; i < ecu->dtc_count; i++)
    {
        const DTC *dtc = &ecu->dtcs[i];

        fprintf(fp, "    {\n");
        fprintf(fp, "      \"code\": \"%s\",\n", dtc->code);
        fprintf(fp, "      \"description\": \"%s\",\n",
                dtc->description);
        fprintf(fp, "      \"status\": \"%s\",\n",
                dtc->status == DTC_ACTIVE ? "ACTIVE" : "INACTIVE");
        fprintf(fp, "      \"occurrence_count\": %u,\n",
                dtc->occurrence_count);
        fprintf(fp, "      \"consecutive_failures\": %u,\n",
                dtc->consecutive_failures);
        fprintf(fp, "      \"confirmed\": %s,\n",
                dtc->confirmed ? "true" : "false");
        fprintf(fp, "      \"intermittent\": %s\n",
                dtc->intermittent ? "true" : "false");
        fprintf(fp, "    }%s\n",
                i + 1 < ecu->dtc_count ? "," : "");
    }

    fprintf(fp, "  ],\n");

    fprintf(fp, "  \"freeze_frame\": ");

    first = 1;

    for (i = 0; i < ecu->dtc_count; i++)
    {
        const DTC *dtc = &ecu->dtcs[i];

        if (dtc->freeze_frame_valid)
        {
            fprintf(fp, "{\n");
            fprintf(fp, "    \"coolant_temp_c\": %.2f,\n",
                    dtc->freeze_frame.coolant);
            fprintf(fp, "    \"oil_pressure_bar\": %.2f,\n",
                    dtc->freeze_frame.oil_pressure);
            fprintf(fp, "    \"battery_voltage_v\": %.2f,\n",
                    dtc->freeze_frame.battery);
            fprintf(fp, "    \"rpm\": %u,\n",
                    dtc->freeze_frame.rpm);
            fprintf(fp, "    \"speed\": %u\n",
                    dtc->freeze_frame.speed);
            fprintf(fp, "  }");

            first = 0;
            break;
        }
    }

    if (first)
        fprintf(fp, "null");

    fprintf(fp, "\n}\n");

    if (fclose(fp) != 0)
    {
        printf("ERROR: JSON file write failed.\n");
        return 0;
    }

    printf("JSON export successful.\n");
    return 1;
}
