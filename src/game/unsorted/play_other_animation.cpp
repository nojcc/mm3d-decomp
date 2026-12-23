/* armcc 5.04 b82 matched TU. */
/* FUN_005f5c04 (0x5F5C04): plays its other animation, at its end if asked. Written from the game's code. */
#include "global.h"

struct Unk5F5C04Bits {
    /* 0x0 */ u32 on;
    /* 0x4 */ u32 off;
};

struct Unk5F5C04State {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Unk5F5C04Bits bits; // as UiWidgetPlace's flags and activeFlags

    void Hide() {
        if (bits.on & UI_WIDGET_VISIBLE) {
            Unk5F5C04Bits next;

            next.on = (bits.on & ~UI_WIDGET_VISIBLE) | UI_WIDGET_VISIBLE_CHANGED;
            next.off = bits.off & ~UI_WIDGET_VISIBLE_CHANGED;
            bits = next;
        }
    }
};

struct Unk5F5C04Widget {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ Unk5F5C04State state;
};

struct Unk5F5C04 {
    /* 0x000 */ char unk_000[0x1C8];
    /* 0x1C8 */ UiAnimPlayer* player;
    /* 0x1CC */ char unk_1CC[0x54];
    /* 0x220 */ UiAnim* anims[2];
    /* 0x228 */ char unk_228[0x8];
    /* 0x230 */ Unk5F5C04Widget* widget;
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
            self->widget->state.Hide();
        }
    } else if (atEnd) {
        if (self->player->frame != (f32)anim->frameCount) {
            UiAnimPlayer_SetFrame(self->player, anim->frameCount);
        }
    }
}
}
