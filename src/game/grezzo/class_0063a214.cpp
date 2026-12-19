/* armcc 5.04 b82 matched TU. */
/* A limb callback object (include/grezzo/class_0063a214.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its key function (slot 0) is defined here, so this
 * file emits its vtable. */
#include "grezzo/class_0063a214.h"

void Unk63A214::vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos) {
    if ((unk_08 == 0 && limbIndex == 1) || (unk_08 == 1 && limbIndex == 2)) {
        FUN_0022cd1c(mtx, &unk_04->mtx);
    }
}
