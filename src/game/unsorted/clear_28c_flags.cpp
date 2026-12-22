/* armcc 5.04 b82 matched TU. */
/* FUN_00464554 (0x464554): when the byte at +0x28C is set, calls FUN_003e3018 on +0x1FC, clears the fields at +0x28C,
 * +0x28D and +0x2A0 and bit 0 of the actor's flags. Written from the game's code. */
#include "global.h"

typedef struct Unk464554 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ char unk_1FC[0x90];
    /* 0x28C */ u8 unk_28C;
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ char unk_28E[0x12];
    /* 0x2A0 */ u32 unk_2A0;
} Unk464554;

extern "C" {

void FUN_003e3018(char* p); // 0x3E3018

void FUN_00464554(Unk464554* self) {
    if (self->unk_28C) {
        FUN_003e3018(self->unk_1FC);
        self->unk_2A0 = 0;
        self->unk_28D = 0;
        self->unk_28C = 0;
        self->actor.flags &= ~1;
    }
}
}
