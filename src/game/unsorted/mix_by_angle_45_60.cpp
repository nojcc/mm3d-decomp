/* armcc 5.04 b82 matched TU. */
/* FUN_002ea5bc (0x2EA5BC): mixes two values by how far the actor's angle is between 45 and 60. Written from the game's
 * code. */
#include "global.h"

struct Unk2EA5BC {
    /* 0x000 */ char unk_000[0x210];
    /* 0x210 */ f32 unk_210;
}; // size = 0x214

extern "C" {

f32 FUN_002ea5bc(Unk2EA5BC* self, f32 from, f32 to) {
    f32 v = self->unk_210;
    if (v < 45.0f) {
        v = 45.0f;
    } else if (v > 60.0f) {
        v = 60.0f;
    }
    v = (v - 45.0f) * (1.0f / 15.0f);
    return from + (to - from) * v;
}
}
