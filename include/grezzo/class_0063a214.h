// The class whose vtable address point is 0x63A214 (header at 0x63A20C), a limb callback object deriving from
// Unk63BDE4 (include/grezzo/class_0063a7d4.h); the code at 0x493A30 builds it, with its first argument as unk_04 and
// the first byte its second points to as unk_08. No assert string names it.
#ifndef MM3D_CLASS_0063A214_H
#define MM3D_CLASS_0063A214_H

#include "grezzo/class_0063a7d4.h"

struct Unk63A214Owner {
    /* 0x000 */ char unk_000[0x3D4];
    /* 0x3D4 */ MtxF mtx; // a rotation slot 0 puts on one limb
};

struct Unk63A214 : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx,
                  Vec3f* pos); // [0] 0x5A4E64: limb 1 (unk_08 0) or 2 (unk_08 1) takes unk_04's rotation

    /* 0x04 */ Unk63A214Owner* unk_04;
    /* 0x08 */ s32 unk_08;
};

#endif
