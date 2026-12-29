/* armcc 5.04 b82 matched TU. */
/* FUN_005f04f0 (0x5F04F0): shows its entries for a count and an offset. Written from the game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

struct Unk5F04F0 {
    /* 0x000 */ char unk_000[0x18C];
    /* 0x18C */ UiWidget* widget;
    /* 0x190 */ char unk_190[0x80];
    /* 0x210 */ UiAnimPlayer* players[5];
    /* 0x224 */ char unk_224[0x48];
    /* 0x26C */ UiAnim* anims[21];
    /* 0x2C0 */ char unk_2C0[0x1];
    /* 0x2C1 */ u8 unk_2C1;
    /* 0x2C2 */ char unk_2C2[0xE];
    /* 0x2D0 */ s32 count;
    /* 0x2D4 */ s32 offset;
};

extern "C" {

void FUN_005f04f0(Unk5F04F0* self, s32 count, s32 offset) {
    s32 first;
    s32 i;

    self->count = count;
    self->offset = offset;
    UiWidget_SetVisible(&self->widget->place, 1);
    first = self->offset + 2;
    if (self->count >= 4) {
        if (self->count + self->offset < 3) {
            if (self->offset <= -3) {
                first = 0;
            }
        } else if (self->offset > -3) {
            first = 5 - self->count;
        } else {
            first = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (i < count) {
            s32 frame = i + offset;

            if (frame < 0) {
                frame = 3 - frame;
            }
            UiAnimPlayer_SetAnim(self->players[i], self->anims[i + first]);
            UiAnimPlayer_SetFrame(self->players[i], frame);
        } else {
            UiAnimPlayer_SetAnim(self->players[i], NULL);
        }
    }
    if (count < 2) {
        self->unk_2C1 = 1;
    }
}
}
