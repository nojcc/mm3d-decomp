/* armcc 5.04 b82 matched TU. */
/* FUN_001314c0 (0x1314C0): sets the byte at +8 once the word at +4 of the object at +4 is 3. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1314C0Sub {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s32 unk_4;
} Unk1314C0Sub;

typedef struct Unk1314C0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1314C0Sub* unk_4;
    /* 0x8 */ u8 unk_8;
} Unk1314C0;

extern "C" {

void FUN_001314c0(Unk1314C0* self) {
    if (!self->unk_8) {
        if (self->unk_4->unk_4 == 3) {
            self->unk_8 = true;
        }
    }
}
}
