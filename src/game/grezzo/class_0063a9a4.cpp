/* armcc 5.04 b82 matched TU. */
/* Two limb callback objects (include/grezzo/class_0063a9a4.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Neither class's key function (slot 0) is placed
 * here (Unk63A9D0's is NON_MATCHING, and emits its vtable when built). Unk63A9D0's empty slot 2 was FUN_005c3538 in
 * src/game/unsorted/empty_and_const.cpp. */
#include "grezzo/class_0063a9a4.h"
#include "grezzo/class_0063c030.h" // FUN_0021b640

void Unk63A9A4::Set(void* arg, struct Actor* actor, Unk63A9A4Joints* joints) {
    this->actor = actor;
    this->arg = arg;
    this->joints = joints;
}

void Unk63A9A4::vfunc_08(s32 limbIndex, MtxF* mtx) {
    if (joints != NULL && unk_14 != NULL) {
        unk_14(arg, limbIndex, mtx, actor);
    }
}

#ifdef NON_MATCHING
// Registers only: the game keeps mtxs in r3 and moves mtx into r0 and r1 last; armcc loads mtxs into r0.
void Unk63A9D0::vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos) {
    if (mtxs != NULL) {
        FUN_0021b640(mtx, mtx, &mtxs[limbIndex]);
    }
}
#endif

void Unk63A9D0::vfunc_08(s32 limbIndex, MtxF* mtx) {
}
