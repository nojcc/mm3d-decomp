/* armcc 5.04 b82 matched TU. */
/* FUN_00322768 (0x322768): sets the vector at +0x244 to the focus's x, the position's y and the focus's z, then sets
 * the collider at +0x1F8 in the collision check context. Written from the game's code. */
#include "global.h"

typedef struct Unk322768 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Collider collider;
    /* 0x210 */ char unk_210[0x34];
    /* 0x244 */ Vec3f pos;
} Unk322768;

extern "C" {

void FUN_00322768(Unk322768* self, PlayState* play) {
    Vec3f pos;

    CopyF32(&pos.x, &self->actor.focus.pos.x);
    CopyF32(&pos.y, &self->actor.world.pos.y);
    CopyF32(&pos.z, &self->actor.focus.pos.z);
    self->pos = pos;
    FUN_002130a4(play, &play->colChkCtx, &self->collider);
}
}
