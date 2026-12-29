/* armcc 5.04 b82 matched TU. */
/* FUN_005f5c04 (0x5F5C04): plays its other animation, at its end if asked. Written from the game's code. */
#include "global.h"

struct Unk5F5C04 {
    /* 0x000 */ char unk_000[0x1C8];
    /* 0x1C8 */ UiAnimPlayer* player;
    /* 0x1CC */ char unk_1CC[0x54];
    /* 0x220 */ UiAnim* anims[2];
    /* 0x228 */ char unk_228[0x8];
    /* 0x230 */ UiWidget* widget;
};

extern "C" {

void FUN_005f5c04(Unk5F5C04* self, s32 on, s32 atEnd) {
    f32 frame = 0.0f;
    UiAnim* anim = self->anims[on ^ 1];

    if (self->player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(self->player, anim, 0, frame);
        if (on) {
            UiWidget_Hide(&self->widget->place);
        }
    } else if (atEnd) {
        if (self->player->frame != (f32)anim->frameCount) {
            UiAnimPlayer_SetFrame(self->player, anim->frameCount);
        }
    }
}
}
