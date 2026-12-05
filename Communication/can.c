
#include "can.h"

/* Validate Classical CAN frame */
int validate_can(const CANFrame *frame)
{
    if (frame == NULL)
        return 0;

    /* Standard 11-bit CAN identifier */
    if (frame->id > CAN_MAX_ID)
        return 0;

    /* Classical CAN supports maximum 8 data bytes */
    if (frame->dlc > CAN_MAX_DLC)
        return 0;

    return 1;
}

