// The class whose vtable address point is 0x63A45C (header at 0x63A454), the player's second limb callback object,
// deriving from Unk63BDE4 (include/grezzo/class_0063a7d4.h); the player code at 0x1F6770 builds it. No assert string
// names it.
#ifndef MM3D_CLASS_0063A45C_H
#define MM3D_CLASS_0063A45C_H

#include "grezzo/class_0063a7d4.h"

// What the skeleton's model (SkelAnime.model) keeps at 0x90: a matrix per limb, at 0x1C.
struct Unk63A45CModelJoints {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ MtxF* mtx;
};

struct Unk63A45CModel {
    /* 0x00 */ char unk_00[0x90];
    /* 0x90 */ Unk63A45CModelJoints* joints;
};

struct Unk63A45C : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos); // [0] 0x5B5998: empty
    void vfunc_08(s32 limbIndex, MtxF* mtx); // [2] 0x5B599C: limbs 1 and 2 take the model's limb 12 and 13 matrices

    /* 0x04 */ struct Player* player;
};

#endif
