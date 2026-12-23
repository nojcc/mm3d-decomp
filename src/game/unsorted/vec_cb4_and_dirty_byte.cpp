/* armcc 5.04 b82 matched TU. */
/* FUN_00126314 (0x126314): sets the vector at +0xCB4 and marks it set. Written from the game's code. */
#include "global.h"

typedef struct Unk126314 {
    /* 0x000 */ char unk_000[0xCB4];
    /* 0xCB4 */ Vec3f unk_CB4;
    /* 0xCC0 */ char unk_CC0[0x89];
    /* 0xD49 */ u8 unk_D49;
} Unk126314;

extern "C" {

void FUN_00126314(Unk126314* self, f32 x, f32 y, f32 z) {
    self->unk_CB4.x = x;
    self->unk_CB4.y = y;
    self->unk_CB4.z = z;
    self->unk_D49 = 1;
}
}
