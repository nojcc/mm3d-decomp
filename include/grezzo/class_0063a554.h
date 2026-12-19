// The class whose vtable address point is 0x63A554 (header at 0x63A54C), a limb callback object deriving from
// Unk63BDE4 (include/grezzo/class_0063a7d4.h); the code at 0x34D0F0 builds it. No assert string names it.
#ifndef MM3D_CLASS_0063A554_H
#define MM3D_CLASS_0063A554_H

#include "grezzo/class_0063a7d4.h"

struct Unk63A554 : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos); // [0] 0x5B6538: empty
    void vfunc_08(s32 limbIndex, MtxF* mtx);             // [2] 0x5B653C: moves limb 2 along z by the angle's cosine

    /* 0x04 */ struct Actor* actor;
    /* 0x08 */ u16 angle;
};

#endif
