/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B9FC (include/grezzo/class_0063b9fc.h): its slots 11 and 9. No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "grezzo/class_0063b9fc.h"

void Unk63B9FC::FUN_005e0d38(Vec3f* pos) {
    CopyF32(&unk_74.x, &pos->x);
    CopyF32(&unk_74.y, &pos->y);
    CopyF32(&unk_74.z, &pos->z);
}

void Unk63B9FC::FUN_005e0d54(Vec3f* pos) {
    CopyF32(&unk_5C.x, &pos->x);
    CopyF32(&unk_5C.y, &pos->y);
    CopyF32(&unk_5C.z, &pos->z);
}
