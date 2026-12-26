/* armcc 5.04 b82 matched TU. */
/* FUN_005edc08 (0x5EDC08): multiplies a matrix by each of a skeleton's (include/grezzo/class_0063bbb4.h). Written from
 * the game's code. */
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063c030.h" // FUN_0021b640

static inline void Mtx_Mul(MtxF& dest, const MtxF& a, const MtxF& b) {
    FUN_0021b640(&dest, &a, &b);
}

extern "C" void FUN_005edc08(Unk5EDC08* self, const MtxF* mtx) {
    for (s32 i = 0; i < self->file->list->count; i++) {
        Mtx_Mul(self->unk_24[i], *mtx, self->unk_1C[i]);
    }
}
