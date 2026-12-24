/* armcc 5.04 b82 matched TU. */
/* FUN_001b2cf8 (0x1B2CF8): passes its arguments to FUN_001c5ba0 or FUN_001c5ae8. Written from the game's code. */
#include "global.h"

typedef struct Unk1B2CF8 {
    /* 0x0000 */ char unk_0000[0x1EE];
    /* 0x01EE */ u8 unk_01EE;
    /* 0x01EF */ char unk_01EF[0x421F];
    /* 0x440E */ u8 unk_440E;
} Unk1B2CF8;

extern "C" {

void FUN_001b2cf8(Unk1B2CF8* self, void* b, void* c, void* d, s32 arg4) {
    if (self->unk_440E != 0) {
        if (arg4 != 0) {
            FUN_001c5ba0(self, b, c, d);
        } else {
            FUN_001c5ae8(self, b, c, d);
        }
    } else if (self->unk_01EE != 0 && arg4 != 0) {
        FUN_001c5ba0(self, b, c, d);
    }
}
}
