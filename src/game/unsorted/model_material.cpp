/* armcc 5.04 b82 matched TU. */
/* A model's material flags (ModelMaterial, include/z3Dactor.h), and two wrappers that set a material's colour:
 * FUN_002c0dd8 passes a skeleton's model to FUN_001ff064 (the material constant colour, docs/player_draw.md), and
 * FUN_002c0df0 passes four floats to FUN_001e4adc as a Color_RGBAf. FUN_002c0dd8 reads the model into a local first:
 * the game loads it before the stack argument, which the call's argument alone does not give. FUN_0061867c, a slot
 * of the vtable whose slots run from 0x61FD58 (a class not laid out; it does not read its object), runs slot 3 of a
 * model's unk_A0 (FUN_005ec1c4) unless the model's resource (FUN_001f26c8) has unk_06 set. FUN_0020eac4 sets one
 * constant colour, given as four floats, in each of a model's materials; FUN_001ff064's material index is an s8 (the
 * game extends the loop's counter at the call). Written from the game's
 * code. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/class_0063bce4.h"

extern "C" {

void FUN_001ff064(void* model, s8 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4); // 0x1FF064
void FUN_001e4adc(void* model, Color_RGBAf* color, s32 arg2, s32 arg3);                            // 0x1E4ADC
void* FUN_005ec1c4(void* model);                                                                   // 0x5EC1C4

void FUN_001e4d54(void* material, s32 index) {
    ModelMaterial* self = (ModelMaterial*)material;

    self->flags |= 1 << index;
}

void FUN_002c0dd8(SkelAnime* skelAnime, s8 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4) {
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

void FUN_0061867c(void* self, Model* model) {
    if ((FUN_001f26c8(model) == NULL) || (((Unk63BBB4Resource*)FUN_001f26c8(model))->unk_06 == 0)) {
        FUN_005ec1c4(model);
    }
}

void FUN_0020eac4(Model* model, s32 constantIndex, s32 arg4, f32 r, f32 g, f32 b, f32 a) {
    Color_RGBAf color = { r, g, b, a };
    s32 i;
    s32 count = model->unk_A0->vfunc_30()->materials[0]->count;

    for (i = 0; i < count; i++) {
        FUN_001ff064(model, i, constantIndex, &color, arg4);
    }
}
}
