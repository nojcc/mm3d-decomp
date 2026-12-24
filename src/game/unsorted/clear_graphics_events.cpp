/* armcc 5.04 b82 matched TU. */
/* FUN_001150bc (0x1150BC): registers its handler, then clears the functions and arguments of D_006A3E14's events 0 to
 * 12 and 15. Written from the game's code. */
#include "global.h"
#include "unk_6a3e14.h"

static inline void ClearEvent(Unk6A3E14* self, s32 event) {
    self->funcs[event] = NULL;
    self->args[event] = NULL;
}

extern "C" {

void FUN_001150bc(void) {
    Unk6A3E14* self;

    FUN_00124688(0x12385C, 0);
    self = &D_006A3E14;
    ClearEvent(self, 0);
    ClearEvent(self, 1);
    ClearEvent(self, 2);
    ClearEvent(self, 3);
    ClearEvent(self, 4);
    ClearEvent(self, 5);
    ClearEvent(self, 6);
    ClearEvent(self, 7);
    ClearEvent(self, 8);
    ClearEvent(self, 9);
    ClearEvent(self, 10);
    ClearEvent(self, 11);
    ClearEvent(self, 12);
    ClearEvent(self, 15);
}
}
