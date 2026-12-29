/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005960ac (0x5960AC): makes a textured quad: a texture with the data of the sampler it is given, the texture's
 * sampler, the draw list and the drawer. Written from the game's code. */
#include <new>
#include "grezzo/class_0063badc.h"
#include "global.h"
#include "source_locations.h"
#include "unk_14d7a4.h"
#include "unk_168600.h"

// One textured quad with its draw list, as far as this function writes it.
typedef struct Unk5960ACQuad {
    /* 0x000 */ Unk63C030* model;
    /* 0x004 */ Unk79CEC0 list;
    /* 0x208 */ Unk1F202C sampler;
    /* 0x234 */ Unk63BADC* texture;
} Unk5960ACQuad; // size = 0x238

// What a sampler's first word points at, as far as this reads it.
typedef struct Unk5960ACImage {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ void* data;
} Unk5960ACImage;

extern "C" {

#ifdef NON_MATCHING
// About 63 words off.
void FUN_005960ac(void* self, Unk5960ACQuad* quad, void* arg2, Unk63BADC* format, Unk1F202C* source, s32 add,
                  s32 arg6) {
    if (source != NULL) {
        void* data = ((Unk5960ACImage*)source->unk_0)->data;

        quad->texture = NULL;
        if (format != NULL) {
            quad->texture = new (FUN_001df978(D_0072F7F0, sizeof(Unk63BADC), LOC_MenuMapState_cpp_3556)) Unk63BADC();
            FUN_0017d8cc(quad->texture, format->GetUnk28(0), data, 0);

            Unk1F1EBCDesc samplerDesc = { { 0x2601, 0x2601, 0x8370, 0x8370 }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };

            FUN_001f1ebc(&quad->sampler, quad->texture->unk_4C, &samplerDesc);
        }
    }

    Unk1F1A30Desc desc;

    desc.entries = D_006282A8;
    desc.unk_004 = format != NULL ? D_006282A8 : NULL;
    desc.unk_008 = NULL;
    desc.entryCount = 0x200;
    desc.indices = format != NULL ? D_00627CA8 : NULL;
    desc.indexCount = 0x300;
    desc.unk_018 = 2;
    desc.unk_01C = 0x104;
    desc.unk_020 = 1;
    desc.unk_022 = arg6 != 0 ? 1 : 2;
    desc.unk_024 = 1;
    desc.combiner.combineRgb = add != 0 ? 0x104 : 0x2100;
    desc.combiner.combineAlpha = 0x2100;
    desc.combiner.scaleRgb = 1;
    desc.combiner.scaleAlpha = 1;
    desc.combiner.bufferRgb = 0x8579;
    desc.combiner.bufferAlpha = 0x8579;
    desc.combiner.sourceRgb[0] = 0x8577;
    desc.combiner.sourceRgb[1] = format != NULL ? 0x84C0 : 0x8576;
    desc.combiner.sourceRgb[2] = 0x8576;
    desc.combiner.operandRgb[0] = 0x300;
    desc.combiner.operandRgb[1] = 0x300;
    desc.combiner.operandRgb[2] = 0x300;
    desc.combiner.sourceAlpha[0] = 0x8577;
    desc.combiner.sourceAlpha[1] = format != NULL ? 0x84C0 : 0x8576;
    desc.combiner.sourceAlpha[2] = 0x8576;
    desc.combiner.operandAlpha[0] = 0x302;
    desc.combiner.operandAlpha[1] = 0x302;
    desc.combiner.operandAlpha[2] = 0x302;
    desc.combiner.unk_24 = 0;
    if (quad->texture == NULL) {
        desc.unk_01C = 0x114;
    }
    FUN_001f1a30(&quad->list, &desc);

    if (source != NULL) {
        FUN_001f1e90(&quad->list, 0, (u32)&quad->sampler);
    }

    Vec3f positions[4] = { { -0.5f, -0.5f, 0.0f }, { 0.5f, -0.5f, 0.0f }, { -0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 0.0f } };

    quad->model = (Unk63C030*)FUN_00167030(FUN_001df8b8(), &quad->list, (s32)arg2, 1);
    FUN_0020af3c(quad->model, &positions[0].x);
    quad->model->unk_248 |= 0x400000;
}
#endif
}
