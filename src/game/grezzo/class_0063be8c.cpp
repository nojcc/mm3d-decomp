/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63BE8C (include/grezzo/class_0063be8c.h). No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Each slot here calls its base's, which the game
 * keeps out of line, so they are not in class_0063bc9c.cpp. The destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_0063be8c.h"

void Unk63BE8C::vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3) {
    Unk63BC9C::vfunc_2C(arg1, arg2, arg3);
}

void Unk63BE8C::vfunc_30() {
    Unk63BC9C::vfunc_30();
}

void Unk63BE8C::vfunc_34() {
    Unk63BC9C::vfunc_34();
}

void Unk63BE8C::vfunc_3C(void* arg1, void* arg2, s32 level) {
    FUN_005e84e0(this, arg1, arg2, level);
    FUN_005e840c(this, arg1, arg2, level);
    FUN_005e8324(this, unk_398, arg2, level);
    FUN_005e87f0(this, unk_39C[0], 0, arg2, level);
    FUN_005e87f0(this, unk_39C[1], 1, arg2, level);
    FUN_005e87f0(this, unk_39C[2], 2, arg2, level);
    FUN_005ee604(level * 6);
}
