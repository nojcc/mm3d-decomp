/* armcc 5.04 b82 matched TU. */
/* FUN_00231fdc (0x231FDC): has the body of zeldaret/mm's PlayerAnimation_InterpJointMorph
 * (https://github.com/zeldaret/mm, CC0-1.0, commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_skelanime.c),
 * with AnimTaskQueue_AddInterp inlined. MM3D takes the skeleton first and reads the tables through its slots 11 and 9.
 * Written from the game's code. */
#include "global.h"

struct Unk231FDC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual SkelJoint* v9();
    virtual void v10();
    virtual SkelJoint* v11();
    char x[0x78];
    u8 unk_7C;
};
typedef struct Unk231FDCP {
    /* 0x0000 */ char unk_0000[0x8D28];
    /* 0x8D28 */ char unk_8D28[4];
} Unk231FDCP;

extern "C" {

void FUN_00231fdc(Unk231FDC* self, Unk231FDCP* play, f32 d) {
    AnimTask* rec = FUN_00232168(play->unk_8D28, self);
    SkelJoint* c = self->v11();

    FUN_00229128(rec, self->unk_7C, self->v9(), c, d);
}
}
