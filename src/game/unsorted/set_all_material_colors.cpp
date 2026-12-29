/* armcc 5.04 b82 matched TU. */
/* FUN_001aef00 (0x1AEF00): sets one of the constant colors of every material of the model, with FUN_001ff064.
 * FUN_00377f9c (0x377F9C): the same for the model of a skeleton. FUN_00378004 (0x378004): the same as FUN_00377f9c,
 * with the color as four floats. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063bce4.h"

extern "C" {

static inline void SetMaterialColor(Model* model, s32 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4) {
    FUN_001ff064(model, materialIndex, constantIndex, color, arg4);
}

void FUN_00377f9c(SkelAnime* self, s32 constantIndex, Color_RGBAf* color, s32 arg3) {
    s32 count = self->model->unk_A0->vfunc_30()->shapes->materials->count;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(self->model, i, constantIndex, color, arg3);
    }
}

void FUN_00378004(SkelAnime* self, s32 constantIndex, s32 arg2, f32 r, f32 g, f32 b, f32 a) {
    Color_RGBAf color = { r, g, b, a };
    s32 count = self->model->unk_A0->vfunc_30()->shapes->materials->count;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(self->model, i, constantIndex, &color, arg2);
    }
}

void FUN_001aef00(Model* model, s32 constantIndex, Color_RGBAf* color, s32 arg3) {
    s32 count = model->unk_A0->vfunc_30()->shapes->materials->count;

    for (s32 i = 0; i < count; i++) {
        SetMaterialColor(model, i, constantIndex, color, arg3);
    }
}
}
