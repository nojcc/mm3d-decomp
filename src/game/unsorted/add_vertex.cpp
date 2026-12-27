/* armcc 5.04 b82. FUN_005eb50c is NON_MATCHING: see the comment on it. */
/* FUN_005eb50c (0x5EB50C): adds a vertex: its position, its color and its index. CopyF32 copies a float where the game
 * copies it through a core register. Written from the game's code. */
#include "global.h"
#include "copy_vec3f.h"

typedef struct Unk5EB50CColor {
    /* 0x0 */ f32 r;
    /* 0x4 */ f32 g;
    /* 0x8 */ f32 b;
    /* 0xC */ f32 a;
} Unk5EB50CColor;

typedef struct Unk5EB50C {
    /* 0x000 */ char unk_000[0x5F8];
    /* 0x5F8 */ s32 vertexCount;
    /* 0x5FC */ Vec3f* positions;
    /* 0x600 */ char unk_600[0x4];
    /* 0x604 */ Unk5EB50CColor* colors;
    /* 0x608 */ char unk_608[0x4];
    /* 0x60C */ s32 indexCount;
    /* 0x610 */ u16* indices;
} Unk5EB50C;

extern "C" {

#ifdef NON_MATCHING
// About 25 words off. It matches with the color copied in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_005eb50c(Unk5EB50C* self, const Vec3f* pos, const Unk5EB50CColor* color) {
    CopyVec3f(&self->positions[self->vertexCount], pos);
    CopyF32(&self->colors[self->vertexCount].r, &color->r);
    CopyF32(&self->colors[self->vertexCount].g, &color->g);
    CopyF32(&self->colors[self->vertexCount].b, &color->b);
    CopyF32(&self->colors[self->vertexCount].a, &color->a);
    self->indices[self->indexCount++] = self->vertexCount;
    self->vertexCount++;
}
#endif
}
