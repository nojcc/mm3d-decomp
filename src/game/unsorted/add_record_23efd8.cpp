/* armcc 5.04 b82 matched TU. */
/* FUN_0023efd8 (0x23EFD8): has the body of zeldaret/mm's PlayerAnimation_CopyJointToMorph
 * (https://github.com/zeldaret/mm, CC0-1.0, commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_skelanime.c),
 * with AnimTaskQueue_AddCopy inlined. MM3D takes the skeleton first and reads the tables through its slots 9 and 11.
 * Written from the game's code. */
#include "global.h"

struct Unk23EFD8V {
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
};
typedef struct Unk23EFD8 {
    /* 0x00 */ Unk23EFD8V vt;
    /* 0x04 */ char unk_04[0x78];
    /* 0x7C */ u8 unk_7C;
} Unk23EFD8;

typedef struct Unk23EFD8P {
    /* 0x0000 */ char unk_0000[0x8D28];
    /* 0x8D28 */ char unk_8D28[4];
} Unk23EFD8P;

extern "C" {

void FUN_0023efd8(Unk23EFD8* self, Unk23EFD8P* play) {
    AnimTask* record = FUN_00232168(play->unk_8D28, self);
    SkelJoint* a = ((Unk23EFD8V*)self)->v9();
    SkelJoint* b = ((Unk23EFD8V*)self)->v11();

    FUN_00232144(record, self->unk_7C, b, a);
}
}
