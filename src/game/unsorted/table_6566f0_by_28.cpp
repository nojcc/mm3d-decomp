/* armcc 5.04 b82 matched TU. */
/* FUN_001464bc (0x1464BC): word N of the table at 0x6566F0, where N is the word at +0x28. Written from the game's code.
 */
#include "global.h"

typedef struct Unk1464BC {
    /* 0x0 */ char unk_0[0x28];
    /* 0x28 */ s32 index;
} Unk1464BC;

extern "C" {

extern u32 D_006566F0[];

u32 FUN_001464bc(Unk1464BC* self) {
    return D_006566F0[self->index];
}
}
