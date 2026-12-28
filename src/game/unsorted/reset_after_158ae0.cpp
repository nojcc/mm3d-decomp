/* armcc 5.04 b82 matched TU. */
/* FUN_00144970 (0x144970): calls FUN_00158ae0 and, when the byte at +4 is set, hands its result to FUN_001594a4 and
 * resets the fields at +4 to +0x10. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c7d4.h"

extern "C" {

void FUN_00144970(Unk63C7D4* self) {
    void* p = FUN_00158ae0();

    if (self->state) {
        FUN_001594a4(p);
        self->unk_08 = -1;
        self->unk_0C = -1;
        self->state = 0;
        self->unk_10 = 0;
    }
}
}
