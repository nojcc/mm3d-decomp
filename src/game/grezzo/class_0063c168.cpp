/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C168. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv).
 * FUN_005f0238, FUN_005f03c4, FUN_005f0b38, FUN_005f1748, FUN_005f1830, FUN_005f226c and FUN_0060ad38 are written from
 * the game's code. With unk_2DE set, FUN_005f0238 tests unk_1CC twice, as the game does (0x5F0284, 0x5F02D4). At
 * 0x60AD38 the tail branch to FUN_0060ad44, the next function, is a NOP. */
#include "grezzo/class_0063c168.h"
#include "grezzo/ui_layouts.h"

Unk63C168::Unk63C168() {
    for (s32 i = 0; i < 5; i++) {
        widgets[i] = NULL;
    }
    unk_1E0 = NULL;
    unk_1E4 = NULL;
    for (s32 i = 0; i < 5; i++) {
        unk_2D8[i] = 0;
    }
}

// Its own slot 3 (0x5FD854) only calls the base's slot 3, and armlink turned that tail call into a NOP because the
// base's function comes next; the destructor calls the base's directly.
Unk63C168::~Unk63C168() {
    Unk63C814::vfunc_0C();
}

void Unk63C168::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

void Unk63C168::vfunc_20() {
}

extern "C" {

UiWidget* FUN_005f0238(Unk63C168* self, f32 x, f32 y) {
    if (FUN_0060ad44(self->unk_1C8, 0, x, y)) {
        return self->unk_1C8;
    }
    if (self->unk_2DE) {
        if (FUN_0060ad44(self->unk_1CC, 0, x, y)) {
            return self->unk_1CC;
        }
    } else {
        if ((self->unk_2C2 == 6) && FUN_0060ad44(self->icons[6], 0, x, y)) {
            return self->icons[6];
        }
        return NULL;
    }
    if (FUN_0060ad44(self->unk_1CC, 0, x, y)) {
        return self->unk_1CC;
    }
    if (FUN_0060ad44(self->unk_188, 0, x, y)) {
        return self->unk_188;
    }
    for (s32 i = 0; i < ARRAY_COUNT(self->icons); i++) {
        if (FUN_0060ad44(self->icons[i], 0, x, y)) {
            return self->icons[i];
        }
    }
    if (self->unk_2C2 == 0xFFFF) {
        return NULL;
    }
    if ((self->unk_2C2 == 5) || (self->unk_2C2 == 6)) {
        if (FUN_0060ad44(self->unk_1D8, 0, x, y)) {
            return self->unk_1D8;
        }
    }
    if (FUN_0060ad44(self->unk_1DC, 0, x, y)) {
        return self->unk_1DC;
    }
    return NULL;
}

void FUN_005f03c4(Unk63C168* self, s32 index) {
    self->unk_2CC = index;

    if (index < 0 || index >= 5 || self->unk_2DE == 0) {
        UiWidget_SetVisible(&FUN_0013be58(self->unk_188, "icon_boss")->place, false);
        UiAnimPlayer_SetAnim(self->setBossIconPlayer, NULL);
    } else if (self->unk_2C4 == index) {
        UiWidget_SetVisible(&FUN_0013be58(self->unk_188, "icon_boss")->place, true);
        UiAnimPlayer_SetAnim(self->setBossIconPlayer, NULL);
    } else {
        UiWidget_SetVisible(&FUN_0013be58(self->unk_188, "icon_boss")->place, false);

        // The frame is the number of the floor's "slider_snap%02d_n": widgets[i] is number 4 - i.
        s32 frame = 5 - index - Unk63C168_GetFirstSlot(self) - 1;

        UiAnimPlayer_SetAnim(self->setBossIconPlayer, UiLayout_FindAnim(self, "switch_icon_boss_anim"));
        UiAnimPlayer_SetFrame(self->setBossIconPlayer, frame);
    }
}

void FUN_005f0b38(Unk63C168* self, s32 index) {
    if ((u32)index < 5) {
        self->unk_2C8 = index;
        if (self->unk_2C4 == index) {
            UiWidget_SetVisible(&FUN_0013be58(self->unk_188, "icon_link")->place, true);
            UiAnimPlayer_SetAnim(self->setLinkIconPlayer, NULL);
        } else {
            UiWidget_SetVisible(&FUN_0013be58(self->unk_188, "icon_link")->place, false);

            s32 frame = 5 - index - Unk63C168_GetFirstSlot(self) - 1;

            UiAnimPlayer_SetAnim(self->setLinkIconPlayer, UiLayout_FindAnim(self, "switch_icon_link_anim"));
            UiAnimPlayer_SetFrame(self->setLinkIconPlayer, frame);
        }
    }
}

void FUN_005f1748(Unk63C168* self, u16 value) {
    self->unk_2C2 = value;
}

void FUN_005f1830(Unk63C168* self) {
    UiAnimPlayer_Play(self->mapInOutPlayer, self->inTouchDirectAnim, 0, 0.0f);
}

void FUN_005f226c(Unk63C168* self) {
    UiAnimPlayer_Play(self->mapInOutPlayer, self->outTouchDirectAnim, 0, 0.0f);
}

bool FUN_0060ad38(Unk63C168* self, f32 x, f32 y) {
    return FUN_0060ad44(self->unk_1CC, 0, x, y);
}
}
