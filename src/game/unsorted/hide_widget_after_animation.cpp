/* armcc 5.04 b82 matched TU. */
/* FUN_001786f4 (0x1786F4): unless its byte at +0x1EB is set, sets an animation at its end and hides the widget. Written
 * from the game's code. */
#include "grezzo/ui_layouts.h"

typedef struct Unk1786F4Widget {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ UiWidgetPlace place;
} Unk1786F4Widget;

typedef struct Unk1786F4 {
    /* 0x000 */ char unk_000[0x18];
    /* 0x018 */ Unk1786F4Widget* widget;
    /* 0x01C */ char unk_01C[0x98];
    /* 0x0B4 */ UiAnimPlayer* player;
    /* 0x0B8 */ char unk_0B8[0x4];
    /* 0x0BC */ UiAnim* anim;
    /* 0x0C0 */ char unk_0C0[0x12B];
    /* 0x1EB */ u8 unk_1EB;
} Unk1786F4;

extern "C" {

s32 FUN_001786f4(void* mainScreen) {
    Unk1786F4* self = (Unk1786F4*)mainScreen;

    if (!self->unk_1EB) {
        UiAnimPlayer_Play(self->player, self->anim, 0, 3.4028235e+38f);
        if (!self->unk_1EB) {
            UiWidget_SetVisible(&self->widget->place, false);
        }
    }
}
}
