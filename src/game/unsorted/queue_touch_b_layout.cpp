/* armcc 5.04 b82 matched TU. */
/* FUN_005aaec0 (0x5AAEC0): queues the touch screen's layout touchB on 5, when there is one. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void FUN_005aaec0(ScheduleScreen* self) {
    if (self->touchB != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchB, 5, 0);
    }
}
}
