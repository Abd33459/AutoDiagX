
#ifndef AUTODIAGX_TYPES_H
#define AUTODIAGX_TYPES_H

/* ========== CONSTANTS ========== */

#define MAX_DTC          5
#define LOG_CAPACITY     5
#define CAN_MAX_ID       0x7FF
#define CAN_MAX_DLC      8
#define MAX_ISOTP        64

#define SID_SESSION      0x10
#define SID_RESET        0x11
#define SID_CLEAR_DTC    0x14
#define SID_READ_DTC     0x19
#define SID_SECURITY     0x27

#define SECURITY_KEY     0xABCD
#define MAX_SECURITY_ATTEMPTS 3

/* ========== ENUMS ========== */

typedef enum
{
    SENSOR_NORMAL,
    SENSOR_WARNING,
    SENSOR_CRITICAL
} SensorStatus;

typedef enum
{
    DTC_INACTIVE,
    DTC_ACTIVE
} DtcStatus;

/* ========== SENSOR DATA ========== */

typedef struct
{
    float coolant_temp;
    float oil_pressure;
    float battery_voltage;
    int rpm;
    int speed;
    SensorStatus status;
} SensorData;

/* ========== FREEZE FRAME ========== */

typedef struct
{
    float coolant_temp;
    float oil_pressure;
    float battery_voltage;
    int rpm;
    int speed;
} FreezeFrame;

/* ========== DTC ========== */

typedef struct
{
    char code[10];
    char description[100];

    DtcStatus status;

    int occurrences;
    int consecutive_failures;

    int confirmed;
    int intermittent;

    FreezeFrame freeze_frame;
} DTC;

/* ========== EVENT LOGGER ========== */

typedef struct
{
    char message[100];
    int event_id;
} DiagnosticEvent;

typedef struct
{
    DiagnosticEvent events[LOG_CAPACITY];
    int count;
} EventLog;

/* ========== SECURITY ========== */

typedef struct
{
    int unlocked;
    int attempts;
} SecurityAccess;

/* ========== DIAGNOSTIC SESSION ========== */

typedef struct
{
    int session_type;
    int active;
} DiagnosticSession;

typedef struct
{
    unsigned char sid;
    unsigned char data[8];
    int length;
} DiagnosticRequest;

/* ========== CAN FRAME ========== */

typedef struct
{
    unsigned int id;
    unsigned char dlc;
    unsigned char data[CAN_MAX_DLC];
} CANFrame;

/* ========== ISO-TP RECEIVER ========== */

typedef struct
{
    unsigned char buffer[MAX_ISOTP];
    int expected_length;
    int received_length;
    int receiving;
} IsoTpReceiver;

/* ========== ECU ========== */

typedef struct
{
    SensorData sensors;

    DTC dtcs[MAX_DTC];
    int dtc_count;

    EventLog event_log;

    SecurityAccess security;
    DiagnosticSession session;

    int scan_count;
} ECU;

#endif

