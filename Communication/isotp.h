
#ifndef ISOTP_H
#define ISOTP_H

#include "../autodiagx_types.h"

/* Initialize ISO-TP receiver */
void isotp_init(IsoTpReceiver *receiver);

/* Receive and reassemble ISO-TP frames */
int isotp_receive(IsoTpReceiver *receiver,
                  const CANFrame *frame);

#endif

