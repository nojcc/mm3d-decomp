/* armcc 5.04 b82 matched TU. */
/* FUN_005b08f4 (0x5B08F4): plays the page's animation, as the save allows. Written from the game's code. */
#include "global.h"

typedef struct Unk5B08F4 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ void* layout;
    /* 0x38 */ char unk_38[0x3C];
    /* 0x74 */ void* player;
} Unk5B08F4;

extern "C" {

void FUN_005b08f4(Unk5B08F4* self) {
    FUN_001cfcac();
    s32 list = FUN_001bb178();
    void* anim = UiLayout_FindAnim(self->layout, list == 0 ? "in_update_anim" : "in_up_questlist_anim");

    UiAnimPlayer_Play(self->player, anim, 0, 0.0f);
}
}
