/* armcc 5.04 b82 matched TU. */
/* FUN_001162b4 (0x1162B4): frees the requests that are done, and their data. Written from the game's code. */
#include "grezzo/class_0063c104.h"

extern "C" {

void FUN_001162b4(Unk63C104* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (self->requests[i] != NULL && FUN_001cdb04(self->requests[i])) {
            FUN_0012b214(self->requests[i]);
            FUN_001de154(self->requests[i]);
            self->requests[i] = NULL;
        }
    }
}
}
