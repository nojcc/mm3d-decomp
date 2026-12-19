/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63BFF0 (include/grezzo/class_0063bff0.h): slot 4. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bff0.h"

#ifdef NON_MATCHING
// 31 words off: the game negates z first and loads x and y as a pair (vldmia), then multiplies in the same order;
// armcc negates and loads in source order.
void Unk63BFF0::FUN_005ed96c(MtxF* mtx) {
    switch (mode) {
        case 0: {
            Vec3f v;
            f32 rx;
            f32 ry;
            f32 rz;

            v.x = -unk_09C.x;
            v.y = -unk_09C.y;
            v.z = -unk_09C.z;
            rx = mtx->mf[0][0] * v.x + mtx->mf[0][1] * v.y + mtx->mf[0][2] * v.z;
            ry = mtx->mf[1][0] * v.x + mtx->mf[1][1] * v.y + mtx->mf[1][2] * v.z;
            rz = mtx->mf[2][0] * v.x + mtx->mf[2][1] * v.y + mtx->mf[2][2] * v.z;
            unk_0A8.x = rx;
            unk_0A8.y = ry;
            unk_0A8.z = rz;
            break;
        }
        case 1:
            FUN_00224540(&unk_084, mtx, &unk_078);
            break;
    }
}
#endif
