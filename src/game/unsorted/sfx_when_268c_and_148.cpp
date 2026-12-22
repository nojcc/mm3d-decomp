/* armcc 5.04 b82 matched TU. */
/* FUN_0058a250 (0x58A250): plays sound 0x100037F when the byte at +0x268C of its second argument is set and its
 * halfword at +0x148 is 25. Written from the game's code. */
#include "global.h"

typedef struct Unk58A250 {
    /* 0x0 */ char unk_0[0x148];
    /* 0x148 */ u16 unk_148;
    /* 0x14A */ char unk_14A[0x2542];
    /* 0x268C */ u8 unk_268C;
} Unk58A250;

extern "C" {

void FUN_0058a250(void* arg0, Unk58A250* arg1) {
    if (arg1->unk_268C && arg1->unk_148 == 25) {
        Audio_PlaySfx(0x100037F);
    }
}
}
