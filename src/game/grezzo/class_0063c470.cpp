/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C470. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c470.h"

Unk63C470::Unk63C470() {
}

void Unk63C470::vfunc_28(s32 arg) {
    UiWidget_SetMessage(this, widget, arg, 0, 1, 0, 0);
}

void Unk63C470::vfunc_20() {
}

void Unk63C470::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C470::~Unk63C470() {
    vfunc_0C();
}

extern "C" {

Vec3f* FUN_005f7dc8(Unk63C470* self, u8 song) {
    return &self->songPositions[song]->place.translate;
}

bool FUN_005f7e84(Unk63C470* self, u8 song) {
    return self->songWidgets[song]->place.alpha > 0.0f;
}

// 0x5F7ED8: shows the player's form's frame.
void FUN_005f7ed8(Unk63C470* self, s32 form) {
    switch (form) {
        case PLAYER_FORM_GORON:
            UiAnimPlayer_SetFrame(self->imagePlayer, 2.0f);
            break;
        case PLAYER_FORM_ZORA:
            UiAnimPlayer_SetFrame(self->imagePlayer, 3.0f);
            break;
        case PLAYER_FORM_DEKU:
            UiAnimPlayer_SetFrame(self->imagePlayer, 1.0f);
            break;
        case PLAYER_FORM_FIERCE_DEITY:
        case PLAYER_FORM_HUMAN:
            UiAnimPlayer_SetFrame(self->imagePlayer, 0.0f);
            break;
    }
}
}
