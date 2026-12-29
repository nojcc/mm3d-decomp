/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63BD58 (include/grezzo/class_0063bd58.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this file
 * does not emit the vtable. Slots 11 to 13 only call Unk63BC9C's, each the function after it, and armlink's --branchnop
 * made those tail calls NOPs. */
#include "grezzo/class_0063bd58.h"

void Unk63BD58::vfunc_34() {
    Unk63BC9C::vfunc_34();
}

void Unk63BD58::vfunc_30() {
    Unk63BC9C::vfunc_30();
}

void Unk63BD58::vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3) {
    Unk63BC9C::vfunc_2C(arg1, arg2, arg3);
}

void Unk63BD58::vfunc_3C(void* arg1, void* arg2, s32 level) {
    FUN_005e84e0(this, arg1, arg2, level);
    FUN_005e840c(this, arg1, arg2, level);
    FUN_005e8324(this, unk_398, arg2, level);
    FUN_005e89e4(this, unk_39C[0], 0, arg2, level);
    FUN_005e89e4(this, unk_39C[1], 1, arg2, level);
    FUN_005e89e4(this, unk_39C[2], 2, arg2, level);
    FUN_005ee604(level * 6);
}
