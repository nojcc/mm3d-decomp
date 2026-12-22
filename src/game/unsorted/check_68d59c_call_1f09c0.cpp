/* armcc 5.04 b82 matched TU. */
/* FUN_0041a34c (0x41A34C): calls FUN_001f09c0 when the word at +0x22C of D_0068D59C is 0 and the byte at +0x1FF is 2,
 * and returns 0. Written from the game's code. */
#include "global.h"

typedef struct Unk41A34CGlobal {
    /* 0x0 */ char unk_0[0x22C];
    /* 0x22C */ u32 unk_22C;
} Unk41A34CGlobal;

typedef struct Unk41A34C {
    /* 0x0 */ char unk_0[0x1FF];
    /* 0x1FF */ u8 unk_1FF;
} Unk41A34C;

extern "C" {

extern Unk41A34CGlobal D_0068D59C;
void FUN_001f09c0(Unk41A34C* self, PlayState* play); // 0x1F09C0

s32 FUN_0041a34c(Unk41A34C* self, PlayState* play) {
    if (D_0068D59C.unk_22C == 0 && self->unk_1FF == 2) {
        FUN_001f09c0(self, play);
    }
    return 0;
}
}
