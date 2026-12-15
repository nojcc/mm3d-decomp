/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63AB30. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063ab30.h"

#ifdef NON_MATCHING
// 12 words off. The second float arrives on the stack and is passed on; armcc takes it in s1 and
// tail-calls. compiler: Vec3f by value.
void Unk63AB30::vfunc_10(void* a, void* b, void* c, f32 speed, f32 extra) {
    s32 i;

    FUN_001caaf4(unk_08);
    if (unk_164 != 0) {
        unk_164 = 0;
        speed = 0.0f;
    }
    for (i = 0; i < partCount; i++) {
        Unk63AB30Part* part = parts[i];

        if (part != NULL) {
            part->unk_0A = 0;
            FUN_00179e7c(part, speed);
            FUN_0017ffd4(part, this);
        }
    }
    FUN_00179f00(unk_08, a, b, c, speed, extra);
}
#endif
