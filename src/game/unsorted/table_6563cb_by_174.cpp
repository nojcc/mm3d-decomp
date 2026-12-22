/* armcc 5.04 b82 matched TU. */
/* FUN_00612308 (0x612308): byte N of the table at 0x6563CB, where N is the word at +0x174. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk612308 {
    /* 0x0 */ char unk_0[0x174];
    /* 0x174 */ s32 index;
} Unk612308;

extern "C" {

extern u8 D_006563CB[];

u8 FUN_00612308(Unk612308* self) {
    return D_006563CB[self->index];
}
}
