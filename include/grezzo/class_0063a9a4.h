// The classes whose vtable address points are 0x63A9A4 (header at 0x63A99C) and 0x63A9D0 (header at 0x63A9C8), limb
// callback objects deriving from Unk63BDE4 (include/grezzo/class_0063a7d4.h). No assert string names them.
#ifndef MM3D_CLASS_0063A9A4_H
#define MM3D_CLASS_0063A9A4_H

#include "grezzo/class_0063a7d4.h"

// One limb of the joints Unk63A9A4 reads: its matrix, then a position.
struct Unk63A9A4Joint {
    /* 0x00 */ MtxF mtx;
    /* 0x30 */ Vec3f pos;
}; // size = 0x3C

struct Unk63A9A4Joints {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ Unk63A9A4Joint* joints;
};

struct Unk63A9A4 : Unk63BDE4 {
    Unk63A9A4() : actor(NULL), arg(NULL), joints(NULL), unk_10(NULL), unk_14(NULL) {
    }
    void vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos); // [0] 0x5C345C: the limb's matrix and position, then unk_10
    void vfunc_08(s32 limbIndex, MtxF* mtx);             // [2] 0x5C34E0: unk_14, with joints set
    virtual void vfunc_10();                             // [4] 0: --vfe removed it
    virtual ~Unk63A9A4();                                // [5] 0x5C3504, [6] 0 (--vfe removed the deleting one)
    void Set(void* arg, struct Actor* actor, Unk63A9A4Joints* joints); // [7] 0x5C344C

    /* 0x04 */ struct Actor* actor;
    /* 0x08 */ void* arg;
    /* 0x0C */ Unk63A9A4Joints* joints;
    /* 0x10 */ SkelAnimePostLimbDrawMtx unk_10;
    /* 0x14 */ SkelAnimePostLimbDrawMtx unk_14;
};

struct Unk63A9D0 : Unk63BDE4 {
    void vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos); // [0] 0x5C3514: multiplies the limb's matrix by its entry
    void vfunc_08(s32 limbIndex, MtxF* mtx);             // [2] 0x5C3538: empty

    /* 0x04 */ char unk_04[0x1C];
    /* 0x20 */ MtxF* mtxs; // one per limb, or NULL
};

#endif
