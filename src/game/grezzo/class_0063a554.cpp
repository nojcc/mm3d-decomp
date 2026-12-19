/* armcc 5.04 b82 matched TU. */
/* A limb callback object (include/grezzo/class_0063a554.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its key function (slot 0, 0x5B6538) is not
 * defined here, so this file emits no vtable. */
#include "grezzo/class_0063a554.h"

#ifdef NON_MATCHING
// 1 word off: the game adds the offset to the matrix's value (vadd s0, s2, s0); armcc puts the offset first.
void Unk63A554::vfunc_08(s32 limbIndex, MtxF* mtx) {
    if (limbIndex == 2) {
        mtx->mf[2][3] += (s16)(Math_CosS(angle) * -160.0f - 160.0f);
    }
}
#endif
