/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0014d7a4 (0x14D7A4), of z_visfbuf.cpp, which the location record of its allocation names (line 109): makes two
 * textured quads the size of the screen. Written from the game's code; mm's z_visfbuf.c has nothing like it. */
#include "global.h"
#include "source_locations.h"
#include "unk_14d7a4.h"
#include <new>

#ifdef NON_MATCHING
static const u16 sIndices[] = { 0, 1, 2, 3 };
static const Vec3f sPositions[] = {
    { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, { 0.0f, 240.0f, 0.0f }, { 400.0f, 240.0f, 0.0f }
};
static const f32 sColors[4][4] = {
    { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }
};
static const Vec2f sTexCoords[] = {
    { 0.466796875f, 0.779296875f }, { 0.466796875f, 0.0f }, { 0.0f, 0.779296875f }, { 0.0f, 0.0f }
};

static u16 sIndices2[] = { 0, 1, 2, 3 };
static Unk1F1EBCDesc sSamplerDesc = { { 0x2601, 0x2601, 0x812D, 0x812D }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };
static Vec3f sPositions2[] = {
    { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, { 0.0f, 240.0f, 0.0f }, { 400.0f, 240.0f, 0.0f }
};
static f32 sColors2[4][4] = {
    { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }
};
static Vec2f sTexCoords2[] = {
    { 0.466796875f, 0.779296875f }, { 0.466796875f, 0.0f }, { 0.0f, 0.779296875f }, { 0.0f, 0.0f }
};

extern "C" {

// About 10 words off: the game adds to the block's address in place (0x14D7F0), and here the sum is another value.
void FUN_0014d7a4(Unk14D7A4* self, void* texture) {
    memset(self, 0, sizeof(Unk14D7A4));

    if (texture != NULL) {
        u32 heap = FUN_001df8b8();
        u8* block =
            (u8*)FUN_001df978(D_0072F7F0, sizeof(Unk14D7A4Quad) + sizeof(Unk14D7A4Quad2), LOC_z_visfbuf_cpp_109);

        self->quad = (Unk14D7A4Quad*)block;
        self->quad2 = (Unk14D7A4Quad2*)(block + sizeof(Unk14D7A4Quad));

        {
            Unk1F1A30Desc desc = D_00627480;

            desc.entries = sPositions;
            desc.unk_004 = sTexCoords;
            desc.unk_008 = sColors;
            desc.indices = sIndices;

            new (&self->quad->list) Unk79CEC0();
            FUN_001f1a30(&self->quad->list, &desc);
            new (&self->quad->sampler) Unk1F202C();
            self->quad->texture = texture;
            FUN_001f1ebc(&self->quad->sampler, texture, &sSamplerDesc);
            FUN_001f1e90(&self->quad->list, 0, (u32)&self->quad->sampler);
            self->quad->model = FUN_00167120(heap, &self->quad->list, 0, 1);
        }
        {
            Unk1F1A30Desc desc = D_00627598;

            desc.entries = sPositions2;
            desc.unk_004 = sTexCoords2;
            desc.unk_008 = sColors2;
            desc.indices = sIndices2;

            new (&self->quad2->list) Unk79CEC0();
            FUN_001f1a30(&self->quad2->list, &desc);
            self->quad2->model = FUN_00167120(heap, &self->quad2->list, 0, 1);
        }
        self->unk_14 = 1;
        self->unk_15 = 0;
    }
}
}
#endif
