/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C030. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * The destructor is not defined here, so this file does not emit the vtable. */
#include "grezzo/class_0063c030.h"

extern u8 D_006A3A1C;

void Unk63C030::FUN_005eed7c(Unk63C030Visitor* visitor) {
    visitor->vfunc_08(this);
}

#ifdef NON_MATCHING
// 3 words off. It matches with the matrix set through a method that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63C030::buildScaled() {
    FUN_001ee5ac(&unk_48, &unk_18, &unk_0C);
    CopyF32(&unk_78.x, &unk_48.mf[0][3]);
    CopyF32(&unk_78.y, &unk_48.mf[1][3]);
    CopyF32(&unk_78.z, &unk_48.mf[2][3]);
}
#endif

void Unk63C030::FUN_005eea08(Unk63C030Visitor* visitor) {
    visitor->vfunc_10(this);
}

#ifdef NON_MATCHING
// About 2 words off. It matches with the vector set through a method that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63C030::vfunc_1C(MtxF* mtx) {
    FUN_00224540(&unk_84, mtx, &unk_78);
}
#endif

#ifdef NON_MATCHING
// 8 words off. It matches with the matrices set through methods that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63C030::vfunc_34() {
    if (!(unk_248 & 2)) {
        FUN_001ee5ac(&unk_104, &unk_A4, &unk_0C);
        FUN_0021b640(&unk_104, &unk_D4, &unk_104);
        FUN_001c7f54(&unk_104, &unk_98, &unk_104);
        if (!(unk_248 & 8)) {
            FUN_001fe8a0(&unk_48, &unk_104);
        }
    }
}
#endif

void Unk63C030::vfunc_30() {
    if ((unk_248 & 0x20) && (D_006A3A1C != 0)) {
        return;
    }
    if ((unk_248 & 0x40) && (D_006A3A1C != 1)) {
        return;
    }
    unk_94->vfunc_10();
}

void Unk63C030::FUN_005ee47c(Vec3f* v) {
    CopyF32(&unk_98.x, &v->x);
    CopyF32(&unk_98.y, &v->y);
    CopyF32(&unk_98.z, &v->z);
}

void Unk63C030::FUN_005ee604(s32 level) {
    s32 maxLevel = unk_90->info->maxLevel;

    if (maxLevel == 0) {
        maxLevel = 4;
    }
    if (maxLevel >= level && this->level != level) {
        this->level = level;
        FUN_005e5c64(unk_94);
    }
}
