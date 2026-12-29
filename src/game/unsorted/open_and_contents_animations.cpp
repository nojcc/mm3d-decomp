/* armcc 5.04 b82 matched TU. */
/* FUN_005b09bc (0x5B09BC): opens for an update unless it already does. FUN_005b39b0 (0x5B39B0): shows its contents
 * unless they already show. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5B09BC {
    /* 0x000 */ char unk_000[0x40];
    /* 0x040 */ UiLayout* layout;
    /* 0x044 */ char unk_044[0x218];
    /* 0x25C */ UiAnimPlayer* player;
}; // size = 0x260

extern "C" {

s32 FUN_005b09bc(Unk5B09BC* self) {
    UiAnim* anim = UiLayout_FindAnim(self->layout, "open_update_anim");
    s32 result;
    if (self->player->anim == anim) {
        result = false;
    } else {
        result = true;
        UiAnimPlayer_Play(self->player, anim, 0, 0.0f);
    }
    return result;
}

void FUN_005b39b0(Unk5B09BC* self) {
    UiAnim* anim = UiLayout_FindAnim(self->layout, "disp_contents_anim");
    if (self->player->anim != anim) {
        UiAnimPlayer_Play(self->player, anim, 0, 0.0f);
    }
}
}
