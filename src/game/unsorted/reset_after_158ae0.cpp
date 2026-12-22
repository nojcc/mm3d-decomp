/* armcc 5.04 b82 matched TU. */
/* FUN_00144970 (0x144970): calls FUN_00158ae0 and, when the byte at +4 is set, hands its result to FUN_001594a4 and
 * resets the fields at +4 to +0x10. Written from the game's code. */
#include "global.h"

typedef struct Unk144970 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ char unk_5[0x3];
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ u32 unk_10;
} Unk144970;

extern "C" {

void* FUN_00158ae0(Unk144970* self); // 0x158AE0
void FUN_001594a4(void* p);          // 0x1594A4

void FUN_00144970(Unk144970* self) {
    void* p = FUN_00158ae0(self);

    if (self->unk_4) {
        FUN_001594a4(p);
        self->unk_8 = -1;
        self->unk_C = -1;
        self->unk_4 = 0;
        self->unk_10 = 0;
    }
}
}
