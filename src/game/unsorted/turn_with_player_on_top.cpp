/* armcc 5.04 b82 matched TU. */
/* FUN_00559754 (0x559754): spins faster and turns with the player standing by, making ripples. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk559754 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ u8 timer;
    /* 0x211 */ char unk_211[0x15];
    /* 0x226 */ s16 unk_226;
    /* 0x228 */ s16 unk_228;
} Unk559754;

extern "C" {

void FUN_00559754(Unk559754* self, PlayState* play) {
    f32 dist = sqrtf(self->actor.xyzDistToPlayerSq);
    Player* player = GET_PLAYER(play);

    if ((dist < 50.0f) && (player->actor.bgCheckFlags & 1)) {
        s16 step = dist * 80.0f;

        if (step > 2000) {
            step = 2000;
        }
        Math_ApproachS(&self->unk_228, step, 20, 2000);
        Math_ApproachS(&self->unk_226, self->actor.yawTowardsPlayer, 20, 4000);
        if (!(self->timer & 0xF)) {
            EffectSsGRipple_Spawn(play, &self->actor.world.pos, 500, 1000, 0);
        }
    } else {
        Math_ApproachS(&self->unk_228, 0, 20, 256);
    }
    Math_ApproachS(&self->actor.shape.rot.x, 0, 20, 2048);
}
}
