/* armcc 5.04 b82 matched TU. */
/* FUN_001aef00 (0x1AEF00): sets one of the constant colors of every material of the model, with FUN_001ff064.
 * FUN_00377f9c (0x377F9C): the same for the model of a skeleton. FUN_00378004 (0x378004): the same as FUN_00377f9c,
 * with the color as four floats. Written from the game's code. */
#include "global.h"

struct Unk377F9CInfo {
    char unk_00[8];
    s32 materialCount;
};
typedef struct Unk377F9CResource {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk377F9CInfo** info;
} Unk377F9CResource;

struct Unk377F9CObject {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual Unk377F9CResource* GetResource();
};
typedef struct Unk377F9CModel {
    /* 0x00 */ char unk_00[0xA0];
    /* 0xA0 */ Unk377F9CObject* unk_A0;
} Unk377F9CModel;

typedef struct Unk377F9C {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ Unk377F9CModel* model;
} Unk377F9C;

extern "C" {

static inline void SetMaterialColor(Unk377F9CModel* model, s32 materialIndex, s32 constantIndex, Color_RGBAf* color,
                                    s32 arg4) {
    FUN_001ff064(model, materialIndex, constantIndex, color, arg4);
}

void FUN_00377f9c(Unk377F9C* self, s32 constantIndex, Color_RGBAf* color, s32 arg3) {
    s32 count = (*self->model->unk_A0->GetResource()->info)->materialCount;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(self->model, i, constantIndex, color, arg3);
    }
}

void FUN_00378004(Unk377F9C* self, s32 constantIndex, s32 arg2, f32 r, f32 g, f32 b, f32 a) {
    Color_RGBAf color = { r, g, b, a };
    s32 count = (*self->model->unk_A0->GetResource()->info)->materialCount;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(self->model, i, constantIndex, &color, arg2);
    }
}

void FUN_001aef00(Unk377F9CModel* model, s32 constantIndex, Color_RGBAf* color, s32 arg3) {
    s32 count = (*model->unk_A0->GetResource()->info)->materialCount;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(model, i, constantIndex, color, arg3);
    }
}
}
