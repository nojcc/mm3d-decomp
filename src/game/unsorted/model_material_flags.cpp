/* armcc 5.04 b82. All four functions are NON_MATCHING: see the comment on each. */
/* FUN_001b6518 (0x1B6518) and FUN_001b654c (0x1B654C): set a model material's bytes at +0x6 and +0x4F6 and note in
 * unk_4FA whether one has changed. FUN_005e7cdc (0x5E7CDC) and FUN_005e7c70 (0x5E7C70): set one of its colours and a
 * colour's alpha, and while unk_4F2 is set, the first byte for an alpha below 1. Written from the game's code. */
#include "global.h"

static inline void SetUnk006(ModelMaterial* self, s8 value) {
    if (self->unk_006 != value) {
        self->unk_4FA |= 1;
    }
    self->unk_006 = value;
}

extern "C" {

#ifdef NON_MATCHING
// 1 word off. It matches with the change worked out with ^ into a local, which is steering (CONTRIBUTING section 6).
void FUN_001b6518(ModelMaterial* self, s8 value) {
    SetUnk006(self, value);
}
#endif

#ifdef NON_MATCHING
// 1 word off. It matches with the change worked out with ^ into a local, which is steering (CONTRIBUTING section 6).
void FUN_001b654c(ModelMaterial* self, s8 value) {
    if (self->unk_4F6 != value) {
        self->unk_4FA |= 1;
    }
    self->unk_4F6 = value;
}
#endif

#ifdef NON_MATCHING
// 1 word off. It matches with the change worked out with ^ into a local, which is steering (CONTRIBUTING section 6).
void FUN_005e7cdc(ModelMaterial* self, s32 index, f32 r, f32 g, f32 b, f32 a) {
    Color_RGBAf* color = &self->colors[index];

    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
    if (self->unk_4F2) {
        SetUnk006(self, a < 1.0f);
    }
}
#endif

#ifdef NON_MATCHING
// 1 word off. It matches with the change worked out with ^ into a local, which is steering (CONTRIBUTING section 6).
void FUN_005e7c70(ModelMaterial* self, s32 index, f32 a) {
    if (a < 0.0f) {
        a = 0.0f;
    } else if (a > 1.0f) {
        a = 1.0f;
    }
    self->colors[index].a = a;
    if (self->unk_4F2) {
        SetUnk006(self, a < 1.0f);
    }
}
#endif
}
