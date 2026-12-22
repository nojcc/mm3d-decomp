/* armcc 5.04 b82 matched TU. */
/* FUN_003c1f50 (0x3C1F50): puts the actor's target far away from it, on the way to a point. Written from the game's
 * code. */
#include "global.h"

struct Unk3C1F50 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x78];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ char unk_274[4];
    /* 0x278 */ f32 unk_278;
}; // size = 0x27C

extern "C" {

void FUN_003c1f50(Unk3C1F50* self, PlayState* play, Vec3f* pos) {
    f32 dist = 6000.0f;
    if (play->unk_F0E0 == &self->actor) {
        dist = 6000.0f * 0.6f;
    }
    s16 yaw = Math_Atan2S(pos->x - self->actor.world.pos.x, pos->z - self->actor.world.pos.z);
    self->unk_270 = Math_SinS(yaw) * dist * play->sGiantModeScaleFactor;
    self->unk_278 = Math_CosS(yaw) * dist * play->sGiantModeScaleFactor;
}
}
