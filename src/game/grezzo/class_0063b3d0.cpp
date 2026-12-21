/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B3D0 (include/grezzo/class_0063b3d0.h): slot 21, and FUN_005d54f0, which sets unk_18 and
 * unk_1C and resets unk_20 and unk_24 to -1 (callers 0x60B8D4 and 0x60C824, which also call its constructor,
 * 0x5D56D8). Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063b3d0.h"

s32 Unk63B3D0::vfunc_54() {
    if (unk_18 != 0 && unk_1C != 0) {
        return unk_24;
    }
    return unk_14->vfunc_54();
}

void FUN_005d54f0(Unk63B3D0* self, s32 arg1, s32 arg2) {
    self->unk_18 = arg1;
    self->unk_1C = arg2;
    self->unk_20 = -1;
    self->unk_24 = -1;
}
