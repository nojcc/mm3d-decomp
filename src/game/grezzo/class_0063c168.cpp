/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C168. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv).
 * FUN_005f1748, FUN_005f1830, FUN_005f226c and FUN_0060ad38 are written from the game's code. At 0x60AD38 the tail
 * branch to FUN_0060ad44, the next function, is a NOP. */
#include "grezzo/class_0063c168.h"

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
