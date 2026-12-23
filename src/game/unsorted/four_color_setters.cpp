/* armcc 5.04 b82 matched TU. */
/* FUN_005e6cc8 (0x5E6CC8): copies a color to +0x1E0. FUN_005e6cd8 (0x5E6CD8): copies a color to +0x1D0. FUN_005e6dc0
 * (0x5E6DC0): copies a color to +0x1F0. FUN_005e6dd0 (0x5E6DD0): copies a color to +0x200. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5E6CC8 {
    /* 0x000 */ char unk_000[0x1D0];
    /* 0x1D0 */ Color_RGBAf unk_1D0;
    /* 0x1E0 */ Color_RGBAf unk_1E0;
    /* 0x1F0 */ Color_RGBAf unk_1F0;
    /* 0x200 */ Color_RGBAf unk_200;
} Unk5E6CC8;

extern "C" {

static inline void SetColor(Color_RGBAf* dest, f32 r, f32 g, f32 b, f32 a) {
    dest->r = r;
    dest->g = g;
    dest->b = b;
    dest->a = a;
}

void FUN_005e6cc8(Unk5E6CC8* self, const Color_RGBAf* color) {
    SetColor(&self->unk_1E0, color->r, color->g, color->b, color->a);
}

void FUN_005e6cd8(Unk5E6CC8* self, const Color_RGBAf* color) {
    SetColor(&self->unk_1D0, color->r, color->g, color->b, color->a);
}

void FUN_005e6dc0(Unk5E6CC8* self, const Color_RGBAf* color) {
    SetColor(&self->unk_1F0, color->r, color->g, color->b, color->a);
}

void FUN_005e6dd0(Unk5E6CC8* self, const Color_RGBAf* color) {
    SetColor(&self->unk_200, color->r, color->g, color->b, color->a);
}
}
