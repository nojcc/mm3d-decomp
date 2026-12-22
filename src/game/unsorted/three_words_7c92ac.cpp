/* armcc 5.04 b82 matched TU. */
/* FUN_0061a038 (0x61A038): sets the three words of D_007C92AC to 3040, 3680 and 2080. Written from the game's code. */
#include "global.h"

typedef struct Unk7C92AC {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
} Unk7C92AC;

extern "C" {

extern Unk7C92AC D_007C92AC;

void FUN_0061a038(void) {
    D_007C92AC.unk_0 = 3040;
    D_007C92AC.unk_4 = 3680;
    D_007C92AC.unk_8 = 2080;
}
}
