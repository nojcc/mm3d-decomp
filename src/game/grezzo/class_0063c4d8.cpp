/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C4D8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv).
 * FUN_005f84b4 (0x5F84B4) shows a new value and FUN_005f8660 (0x5F8660) a new value and most, if they differ. */
#include "grezzo/class_0063c4d8.h"
#include "copy_vec3f.h"

Unk63C4D8::~Unk63C4D8() {
}

void FUN_005f84b4(Unk63C4D8* self, f32 value) {
    if (self->unk_17C.y != value) {
        self->unk_17C.y = value;
        FUN_005f84d4(self, value, self->unk_17C.z);
    }
}

void FUN_005f8660(Unk63C4D8* self, f32 value, f32 max) {
    if (self->unk_17C.y != value || self->unk_17C.z != max) {
        self->unk_17C.y = value;
        self->unk_17C.z = max;
        FUN_005f84d4(self, value, max);
    }
}

// The gauge's own size, as its element holds it.
struct GaugeElement {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ f32 height;
};

#ifdef NON_MATCHING
// 7 words off. It matches with the gauge set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void Unk63C4D8::vfunc_1C(void* arg) {
    const char* playerName = "main";
    const char* animName = "bar_anim";

    Unk63C814::vfunc_1C(arg);
    player = (UiAnimPlayer*)UiLayout_FindPlayer(this, playerName);
    UiAnimPlayer_Play(player, UiLayout_FindAnim(this, animName), 0, 0.0f);
    FUN_00161958(player);
    bar = (UiWidget*)UiLayout_FindWidget(this, "bar_g");
    CopyF32(&unk_17C.x, &((GaugeElement*)((UiWidget*)UiLayout_FindWidget(this, "gauge_size"))->element)->height);
    unk_17C.y = 0.0f;
    unk_17C.z = 1.0f;
    FUN_005f84d4(this, 0.0f, 1.0f);
    unk_170 = true;
}
#endif
