/* armcc 5.04 b82 matched TU. */
/* FUN_0016e688 (0x16E688): calls FUN_00196c6c with +0x290, its argument and the signed byte at +0x440F. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk16E688 {
    /* 0x0 */ char unk_0[0x290];
    /* 0x290 */ u32 unk_290;
    /* 0x294 */ char unk_294[0x417B];
    /* 0x440F */ s8 unk_440F;
} Unk16E688;

extern "C" {

void FUN_00196c6c(u32* p, void* arg, s32 value); // 0x196C6C

void FUN_0016e688(Unk16E688* self, void* arg) {
    FUN_00196c6c(&self->unk_290, arg, self->unk_440F);
}
}
