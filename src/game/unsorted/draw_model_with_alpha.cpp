/* armcc 5.04 b82 matched TU. */
/* FUN_001115b0 (0x1115B0): gives its model a scale of 1 and its alpha, and draws it, in every state but the first two.
 * Written from the game's code. */
#include "global.h"

struct Unk1115B0Model {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();

    /* 0x004 */ char unk_004[0x15C];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ f32 unk_168;
    /* 0x16C */ s32 unk_16C;
}; // size = 0x170

typedef struct Unk1115B0 {
    /* 0x000 */ char unk_000[0xA0];
    /* 0x0A0 */ Unk1115B0Model* model;
    /* 0x0A4 */ char unk_0A4[0x234];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ char unk_2DC[0x6];
    /* 0x2E2 */ u8 state;
} Unk1115B0; // size = 0x2E4

extern "C" {

void FUN_001115b0(Unk1115B0* self) {
    if (self->state != 0 && self->state != 1 && self->model != NULL) {
        s32 color = self->unk_2D8;
        Unk1115B0Model* model = self->model;
        model->unk_160 = 1.0f;
        model->unk_164 = 1.0f;
        model->unk_168 = 1.0f;
        model->unk_16C = color;
        self->model->vfunc_30();
    }
}
}
