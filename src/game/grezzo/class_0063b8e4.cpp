/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B8E4 (include/grezzo/class_0063b8e4.h): slot 2. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063b8e4.h"

s32 Unk63B8E4::vfunc_08(f32* step, Unk63B8E4Target* target) {
    f32 t = *step * 0.001f;

    target->unk_94 += unk_04 * t;
    target->unk_98 += unk_08 * t;
    return 1;
}
