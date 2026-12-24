/* armcc 5.04 b82 matched TU. */
/* FUN_001cc504 (0x1CC504): passes a byte on to every voice, and keeps it. Written from the game's code. */
#include "global.h"

typedef struct Unk1CC504 {
    /* 0x00 */ void* unk_00[2];
    /* 0x08 */ s32 count;
    /* 0x0C */ char unk_0C[0x17];
    /* 0x23 */ u8 unk_23;
} Unk1CC504;

extern "C" {

void FUN_001cc504(Unk1CC504* self, u8 value) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->unk_00[i] != NULL) {
            FUN_001d6854(self->unk_00[i], value);
        }
    }
    self->unk_23 = value;
}
}
