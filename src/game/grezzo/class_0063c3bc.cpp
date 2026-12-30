/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C3BC. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c3bc.h"
#include "z3Dui.h"

#ifdef NON_MATCHING
// 17 words off. The game tests index 3, then 1, then 2, and stores the three stack words
// separately. armcc folds the zeros and writes them with one stm.
void Unk63C3BC::vfunc_28(s32 index, s32 arg) {
    s32 id = 9;
    s32 a = 0;
    s32 c = 0;

    if (index == 3) {
        id = 0;
    } else if (index == 1) {
        a = -1;
    } else if (index == 2) {
        c = 1;
    }
    UiWidget_SetMessage(this, slots[index], arg, id, a, 1, c);
}
#endif

void Unk63C3BC::vfunc_20() {
    if (widget != NULL) {
        UiWidget_SetLayout(widget, layout);
        widget = NULL;
        layout = NULL;
    }
}

void Unk63C3BC::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C3BC::Unk63C3BC() {
    layout = NULL;
    widget = NULL;
    unk_260 = 0;
    slots[0] = NULL;
    slots[1] = NULL;
    slots[2] = NULL;
    slots[3] = NULL;
}

Unk63C3BC::~Unk63C3BC() {
    vfunc_0C();
}

// What unk_1CC points to: a player's `playing` is at +8 too, but it is read unsigned.
struct Unk5F6B48 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s8 unk_8;
};

extern "C" {

// 0x5F58E0
void FUN_005f58e0(Unk63C3BC* self, bool visible) {
    UiWidgetPlace_SetVisible(&self->unk_248->place, visible);
}

// 0x5F5B78: sets the frame of the item set's player.
void FUN_005f5b78(Unk63C3BC* self, s32 frame) {
    UiAnimPlayer_SetFrame(self->unk_19C, frame);
}

// 0x5F61E8
void FUN_005f61e8(Unk63C3BC* self, bool visible) {
    UiWidgetPlace_SetVisible(&self->unk_230->place, visible);
}

// 0x5F622C
UiLayout* FUN_005f622c(Unk63C3BC* self) {
    return self->widget->layout;
}

// 0x6111BC
f32 FUN_006111bc(Unk63C3BC* self) {
    return self->unk_240->unk_08C.translate.x;
}

// 0x5F6B48
s32 FUN_005f6b48(Unk63C3BC* self) {
    return self->unk_1CC->unk_8;
}
}

extern "C" {

// Shows a layout and an icon, and plays the day's animation from frame num - 1, or the last frame of another for num 0
// or less.
void FUN_005f6264(Unk63C3BC* self, UiLayout* layout, s32 num, s32 iconFrame) {
    s32 index = num - 1;

    UiWidget_SetLayout(self->widget, layout);
    UiWidget_SetTranslateX(&self->unk_240->place, 0.0f);
    UiWidget_SetTranslateY(&self->unk_240->place, 0.0f);
    UiWidget_SetTranslateX(&self->unk_244->place, 0.0f);
    UiWidget_SetTranslateY(&self->unk_244->place, 0.0f);
    UiWidget_SetTranslateX(&self->unk_248->place, 0.0f);
    UiWidget_SetTranslateY(&self->unk_248->place, 0.0f);
    ItemIcon_SetFrame(self->unk_190, iconFrame);
    if (index >= 0) {
        UiAnimPlayer_Play(self->unk_198, self->unk_1D4, 0, index);
        FUN_00161958(self->unk_198);
    } else {
        UiAnimPlayer_Play(self->unk_198, self->unk_1E4, 0, self->unk_1E4->frameCount);
        FUN_00161958(self->unk_198);
        index = 0;
    }
    self->unk_260 = index;
}
}
