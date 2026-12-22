/* armcc 5.04 b82 matched TU. */
/* FUN_005eb50c (0x5EB50C): adds a vertex: its position, its color and its index. CopyF32 copies a float where the game
 * copies it through a core register. Written from the game's code. */
#include "global.h"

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

static inline void Vec3f_CopyWords(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

static inline void Unk5EB50CColor_Copy(Unk5EB50CColor* dst, const Unk5EB50CColor* src) {
    CopyF32(&dst->r, &src->r);
    CopyF32(&dst->g, &src->g);
    CopyF32(&dst->b, &src->b);
    CopyF32(&dst->a, &src->a);
}

void FUN_005eb50c(Unk5EB50C* self, const Vec3f* pos, const Unk5EB50CColor* color) {
    Vec3f_CopyWords(&self->positions[self->vertexCount], pos);
    Unk5EB50CColor_Copy(&self->colors[self->vertexCount], color);
    self->indices[self->indexCount++] = self->vertexCount;
    self->vertexCount++;
}
}
