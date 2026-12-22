/* armcc 5.04 b82 matched TU. */
/* FUN_001765d4 (0x1765D4): bits 8-12 of the halfword at +0xC of its second argument (Play_Update calls it). Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1765D4 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u16 unk_C_lo : 8;
    /* 0xC */ u16 unk_C_mid : 5;
} Unk1765D4;

extern "C" {

u32 FUN_001765d4(void* arg0, Unk1765D4* arg1) {
    return arg1->unk_C_mid;
}
}
