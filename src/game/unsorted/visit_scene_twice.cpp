/* armcc 5.04 b82 matched TU. */
/* FUN_0011125c (0x11125C): has its object visited twice, by one visitor with the matrix and by another. Written from
 * the game's code. */
#include "global.h"

struct Unk61FDB0 {
    Unk61FDB0(const MtxF* src) {
        FUN_001fe8a0(&mtx, src);
    }
    virtual void vfunc_00();

    /* 0x04 */ MtxF mtx;
};

struct Unk61FDDC {
    Unk61FDDC() {
    }
    virtual void vfunc_00();
};

struct Unk11125CObj {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Unk61FDB0* visitor, s32 arg2);
    virtual void vfunc_0C(Unk61FDDC* visitor);
};

struct Unk11125CScene {
    /* 0x000 */ char unk_000[0x408];
    /* 0x408 */ Unk11125CObj obj;
};

struct Unk11125C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk11125CScene* scene;
};

extern "C" {

void FUN_0011125c(Unk11125C* self, const MtxF* mtx) {
    Unk61FDB0 visitor1(mtx);
    Unk11125CObj* obj = &self->scene->obj;

    obj->vfunc_08(&visitor1, 0);

    Unk61FDDC visitor2;

    obj = &self->scene->obj;
    obj->vfunc_0C(&visitor2);
}
}
