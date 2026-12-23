/* armcc 5.04 b82 matched TU. */
/* FUN_005f5a84 (0x5F5A84): plays an animation, from its start or its end, unless it is playing. FUN_005f5b14
 * (0x5F5B14): plays an animation, from its start or its end, unless it is playing. Written from the game's code. */
#include "global.h"

typedef struct Unk5F5A84 {
    /* 0x000 */ char unk_000[0x1CC];
    /* 0x1CC */ UiAnimPlayer* player;
    /* 0x1D0 */ char unk_1D0[0x58];
    /* 0x228 */ UiAnim* anim;
} Unk5F5A84;

typedef struct Unk5F5B14 {
    /* 0x000 */ char unk_000[0x1CC];
    /* 0x1CC */ UiAnimPlayer* player;
    /* 0x1D0 */ char unk_1D0[0x5C];
    /* 0x22C */ UiAnim* anim;
} Unk5F5B14;

extern "C" {

void FUN_005f5a84(Unk5F5A84* self, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anim;
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}

void FUN_005f5b14(Unk5F5B14* self, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anim;
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}
}
