/* armcc 5.04 b82 matched TU. */
/* A model's material flags (ModelMaterial, include/z3Dactor.h), and two wrappers that set a material's colour:
 * FUN_002c0dd8 passes a skeleton's model to FUN_001ff064 (the material constant colour, docs/player_draw.md), and
 * FUN_002c0df0 passes four floats to FUN_001e4adc as a Color_RGBAf. FUN_002c0dd8 reads the model into a local first:
 * the game loads it before the stack argument, which the call's argument alone does not give. Written from the game's
 * code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_001ff064(void* model, s32 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4); // 0x1FF064
void FUN_001e4adc(void* model, Color_RGBAf* color, s32 arg2, s32 arg3);                             // 0x1E4ADC

void FUN_001e4d54(void* material, s32 index) {
    ModelMaterial* self = (ModelMaterial*)material;

    self->flags |= 1 << index;
}

void FUN_002c0dd8(SkelAnime* skelAnime, s32 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4) {
    void* model = skelAnime->model;

    FUN_001ff064(model, materialIndex, constantIndex, color, arg4);
}

void FUN_002c0df0(void* model, s32 arg2, s32 arg3, f32 r, f32 g, f32 b, f32 a) {
    Color_RGBAf color;

    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    FUN_001e4adc(model, &color, arg2, arg3);
}
}
