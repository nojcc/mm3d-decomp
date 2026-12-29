/* armcc 5.04 b82 NON_MATCHING. */
/* HomeSign_MakeQuad (0x11F4E4), of homeRejectIcon.cpp, which the location record of its allocation names (line 113):
 * makes the Home menu sign's quad in the middle of the touch screen, once its file is loaded. Written from the game's
 * code. */
#include <new>
#include "global.h"
#include "unk_singletons_656b44.h"
#include "unk_14d7a4.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// The ctxb's loaded texture, as far as this reads it.
struct Unk11F4E4Texture {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s16 width;
    /* 0x12 */ s16 height;
};

// About 78 words off.
bool HomeSign_MakeQuad(Unk63A044* self) {
    self->texture = new (FUN_001df978(D_0072F7F0, sizeof(Unk63BADC), LOC_homeRejectIcon_cpp_113))
        Unk63BADC(self->request.GetData(), 0, false);
    if (self->texture == NULL) {
        self->unk_2E2 = 0;
        FUN_0012b214(&self->request);
        return false;
    }

    Unk11F4E4Texture* info = (Unk11F4E4Texture*)self->texture->unk_4C;
    f32 width = info->width;
    f32 height = info->height;
    // The touch screen's middle, its long side first.
    Vec3f positions[4] = { { 0.0f } };
    positions[0].x = 160.0f - height * 0.5f;
    positions[0].y = 120.0f - width * 0.5f;
    positions[1].x = 160.0f - height * 0.5f;
    positions[1].y = 120.0f + width * 0.5f;
    positions[2].x = 160.0f + height * 0.5f;
    positions[2].y = 120.0f - width * 0.5f;
    positions[3].x = 160.0f + height * 0.5f;
    positions[3].y = 120.0f + width * 0.5f;

    Vec2f texCoords[4] = { { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } };
    u16 indices[4] = { 0, 1, 2, 3 };
    Unk1F1A30Desc desc;

    desc.entries = positions;
    desc.unk_004 = texCoords;
    desc.unk_008 = NULL;
    desc.entryCount = 4;
    desc.indices = indices;
    desc.indexCount = 4;
    desc.unk_018 = 2;
    desc.unk_01C = 4;
    desc.unk_020 = 1;
    desc.unk_022 = 2;
    desc.unk_024 = 1;
    desc.combiner.combineRgb = 0x2100;
    desc.combiner.combineAlpha = 0x2100;
    desc.combiner.scaleRgb = 1;
    desc.combiner.scaleAlpha = 1;
    desc.combiner.bufferRgb = 0x8579;
    desc.combiner.bufferAlpha = 0x8579;
    desc.combiner.sourceRgb[0] = 0x8577;
    desc.combiner.sourceRgb[1] = 0x84C0;
    desc.combiner.sourceRgb[2] = 0x8576;
    desc.combiner.operandRgb[0] = 0x300;
    desc.combiner.operandRgb[1] = 0x300;
    desc.combiner.operandRgb[2] = 0x300;
    desc.combiner.sourceAlpha[0] = 0x8577;
    desc.combiner.sourceAlpha[1] = 0x84C0;
    desc.combiner.sourceAlpha[2] = 0x8576;
    desc.combiner.operandAlpha[0] = 0x302;
    desc.combiner.operandAlpha[1] = 0x302;
    desc.combiner.operandAlpha[2] = 0x302;
    desc.combiner.unk_24 = 0;
    FUN_001f1a30(&self->list, &desc);

    Unk1F1EBCDesc samplerDesc = { { 0x2600, 0x2600, 0x812F, 0x812F }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };

    FUN_001f1ebc(&self->unk_A4, info, &samplerDesc);
    FUN_001f1e90(&self->list, 0, (u32)&self->unk_A4);
    self->unk_A0 = FUN_00167120(FUN_001df8b8(), &self->list, 0, 1);
    FUN_0012b214(&self->request);
    self->unk_2E2 = 0;
    self->unk_2E0 |= 1;
    return true;
}
#endif
}
