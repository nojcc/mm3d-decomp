/* armcc 5.04 b82 matched TU. */
/* FUN_001cfa74 (0x1CFA74): sets the magic bar's two players to the magic and to the magic to consume, by the capacity.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

typedef struct Unk1CFA74 {
    /* 0x000 */ char unk_000[0x18];
    /* 0x018 */ UiWidget* widget;
    /* 0x01C */ char unk_01C[0x88];
    /* 0x0A4 */ UiAnimPlayer* player;
    /* 0x0A8 */ UiAnimPlayer* player2;
    /* 0x0AC */ char unk_0AC[0x13F];
    /* 0x1EB */ u8 unk_1EB;
} Unk1CFA74;

extern "C" {

s32 FUN_001cfa74(Unk1CFA74* self) {
    if (!self->unk_1EB) {
        f32 magic = (f32)gCommonData.save.magic / (f32)gCommonData.magicCapacity;
        f32 magicToConsume = (f32)gCommonData.magicToConsume / (f32)gCommonData.magicCapacity;

        if (!gCommonData.save.doubleMagicAcquired) {
            magic *= 0.5f;
            magicToConsume *= 0.5f;
        }
        UiAnimPlayer_SetFrame(self->player, magic);
        UiAnimPlayer_SetFrame(self->player2, magicToConsume);
        UiWidget_SetVisible(&self->widget->place, true);
    }
}
}
