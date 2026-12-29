/* armcc 5.04 b82 matched TU. */
/* FUN_005b08f4 (0x5B08F4): plays the page's opening animation, the updates' one while events wait for the notebook.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5B08F4 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ UiLayout* layout;
    /* 0x38 */ char unk_38[0x3C];
    /* 0x74 */ UiAnimPlayer* player;
} Unk5B08F4;

extern "C" {

void FUN_005b08f4(Unk5B08F4* self) {
    s32 empty = FUN_001bb178(FUN_001cfcac());
    UiAnim* anim = UiLayout_FindAnim(self->layout, !empty ? "in_update_anim" : "in_up_questlist_anim");

    UiAnimPlayer_Play(self->player, anim, 0, 0.0f);
}
}
