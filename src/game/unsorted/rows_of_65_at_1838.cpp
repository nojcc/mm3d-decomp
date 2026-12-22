/* armcc 5.04 b82 matched TU. */
/* FUN_00146484 (0x146484): word [N][M] of the 65-word rows at +0x1838. Written from the game's code. */
#include "global.h"

typedef struct Unk146484 {
    /* 0x0 */ char unk_0[0x1838];
    /* 0x1838 */ u32 unk_1838[1][65];
} Unk146484;

extern "C" {

u32 FUN_00146484(Unk146484* self, s32 i, s32 j) {
    return self->unk_1838[i][j];
}
}
