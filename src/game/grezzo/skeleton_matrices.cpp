/* armcc 5.04 b82. FUN_005edc08 is NON_MATCHING: see the comment on it. */
/* FUN_005edc08 (0x5EDC08): multiplies a matrix by each of a skeleton's (include/grezzo/class_0063bbb4.h). Written from
 * the game's code. */
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063c030.h" // FUN_0021b640

#ifdef NON_MATCHING
// 5 words off. It matches with the product written through a helper, taking references, that nothing shows the game
// has, which is steering (CONTRIBUTING section 6).
extern "C" void FUN_005edc08(Unk5EDC08* self, const MtxF* mtx) {
    for (s32 i = 0; i < self->file->list->count; i++) {
        FUN_0021b640(&self->unk_24[i], mtx, &self->unk_1C[i]);
    }
}
#endif
