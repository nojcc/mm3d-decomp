/* armcc 5.04 b82 matched TU. */
/* FUN_005f7fc0 (0x5F7FC0): tests whether a point is in the widget at +0x1AC with FUN_0060ad44 and sets the animation at
 * +0x238, or none, on the player at +0x228 by the result and the bits given; returns the result. Written from the
 * game's code. */
#include "global.h"
#include "z3Dlayout.h"

typedef struct Unk5F7FC0 {
    /* 0x0 */ char unk_0[0x1AC];
    /* 0x1AC */ UiWidget* unk_1AC;
    /* 0x1B0 */ char unk_1B0[0x78];
    /* 0x228 */ UiAnimPlayer* player;
    /* 0x22C */ char unk_22C[0xC];
    /* 0x238 */ UiAnim* anim;
} Unk5F7FC0;

extern "C" {

u32 FUN_005f7fc0(Unk5F7FC0* self, u32 mask, f32 x, f32 y) {
    u32 state = FUN_0060ad44(self->unk_1AC, 0, x, y);

    UiAnimPlayer_SetAnim(self->player, (state & mask) ? self->anim : NULL);
    return state;
}
}
