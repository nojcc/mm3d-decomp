/* armcc 5.04 b82 matched TU. */
/* FUN_005f7fc0 (0x5F7FC0): reads the state of the object at +0x1AC with FUN_0060ad44 and sets the animation at +0x238,
 * or none, on the player at +0x228 by whether it has the bits given; returns the state. Written from the game's code.
 */
#include "global.h"

typedef struct Unk5F7FC0 {
    /* 0x0 */ char unk_0[0x1AC];
    /* 0x1AC */ void* unk_1AC;
    /* 0x1B0 */ char unk_1B0[0x78];
    /* 0x228 */ void* player;
    /* 0x22C */ char unk_22C[0xC];
    /* 0x238 */ void* anim;
} Unk5F7FC0;

extern "C" {

u32 FUN_0060ad44(void* p, s32 arg); // 0x60AD44

u32 FUN_005f7fc0(Unk5F7FC0* self, u32 mask) {
    u32 state = FUN_0060ad44(self->unk_1AC, 0);

    UiAnimPlayer_SetAnim(self->player, (state & mask) ? self->anim : NULL);
    return state;
}
}
