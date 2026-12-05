
#include <string.h>

#include "isotp.h"
#include "can.h"

/* Initialize ISO-TP receiver */
void isotp_init(IsoTpReceiver *receiver)
{
    if (receiver == NULL)
        return;

    memset(receiver, 0, sizeof(IsoTpReceiver));
    receiver->next_sequence = 1;
}

/* Receive and reassemble ISO-TP frames */
int isotp_receive(IsoTpReceiver *receiver,
                  const CANFrame *frame)
{
    unsigned char frame_type;
    unsigned int length;
    unsigned int available;

    if (receiver == NULL || frame == NULL)
        return -1;

    if (!validate_can(frame))
        return -1;

    if (frame->dlc == 0)
        return -1;

    frame_type = (frame->data[0] >> 4) & 0x0F;

    /* Single Frame */
    if (frame_type == 0x00)
    {
        length = frame->data[0] & 0x0F;

        if (length == 0 ||
            length > frame->dlc - 1 ||
            length > MAX_ISOTP)
            return -1;

        memcpy(receiver->buffer,
               &frame->data[1], length);

        receiver->expected_length = length;
        receiver->received_length = length;
        receiver->receiving = 0;

        return 1;
    }

    /* First Frame */
    if (frame_type == 0x01)
    {
        if (frame->dlc < 3)
            return -1;

        length = ((unsigned int)(frame->data[0] & 0x0F) << 8)
                 | frame->data[1];

        if (length <= 7 || length > MAX_ISOTP)
            return -1;

        memset(receiver->buffer, 0, MAX_ISOTP);

        receiver->expected_length = length;

        available = frame->dlc - 2;

        if (available > length)
            available = length;

        memcpy(receiver->buffer,
               &frame->data[2], available);

        receiver->received_length = available;
        receiver->next_sequence = 1;
        receiver->receiving = 1;

        return 0;
    }

    /* Consecutive Frame */
    if (frame_type == 0x02)
    {
        if (!receiver->receiving)
            return -1;

        if (frame->dlc < 2)
            return -1;

        if ((frame->data[0] & 0x0F) !=
            receiver->next_sequence)
        {
            receiver->receiving = 0;
            return -1;
        }

        available = frame->dlc - 1;

        length = receiver->expected_length -
                 receiver->received_length;

        if (available > length)
            available = length;

        memcpy(&receiver->buffer[receiver->received_length],
               &frame->data[1], available);

        receiver->received_length += available;

        receiver->next_sequence =
            (receiver->next_sequence + 1) & 0x0F;

        /* Complete message */
        if (receiver->received_length ==
            receiver->expected_length)
        {
            receiver->receiving = 0;
            return 1;
        }

        return 0;
    }

    /* Flow Control Frame */
    if (frame_type == 0x03)
    {
        return 0;
    }

    /* Unsupported frame type */
    return -1;
}
