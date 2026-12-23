/* armcc 5.04 b82 matched TU. */
/* FUN_004f2c74 (0x4F2C74): as mm's EffectSsDtBubble_Update: moves the effect at random while its flag is set. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk4F2C74 {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ char unk_0C[0x44];
    /* 0x50 */ u16 unk_50;
} Unk4F2C74;

extern "C" {

void FUN_004f2c74(PlayState* play, u32 index, Unk4F2C74* self) {
    if (self->unk_50 == 1) {
        self->pos.x += (Rand_ZeroOne() * 2.0f - 1.0f) * 2.0f * (1.0f / 3.0f);
        self->pos.z += (Rand_ZeroOne() * 2.0f - 1.0f) * 2.0f * (1.0f / 3.0f);
    }
}
}
