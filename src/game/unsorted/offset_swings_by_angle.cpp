/* armcc 5.04 b82 matched TU. */
/* FUN_003de148 (0x3DE148): swings the actor's offset by its angle, turned as the player faces. Written from the game's
 * code. */
#include "global.h"

struct Unk3DE148 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3B8];
    /* 0x5B0 */ Vec3f unk_5B0;
    /* 0x5BC */ char unk_5BC[0x16];
    /* 0x5D2 */ s16 unk_5D2;
    /* 0x5D4 */ s16 unk_5D4;
    /* 0x5D6 */ char unk_5D6[2];
    /* 0x5D8 */ s16 unk_5D8;
    /* 0x5DA */ char unk_5DA[2];
    /* 0x5DC */ f32 unk_5DC;
    /* 0x5E0 */ f32 unk_5E0;
}; // size = 0x5E4

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void FUN_003de148(Unk3DE148* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    self->unk_5D2 = self->unk_5D4 * 2;
    self->unk_5B0.x = Math_SinS(self->unk_5D4) * self->unk_5E0;
    self->unk_5B0.y = Math_SinS(self->unk_5D2) * self->unk_5DC;
    self->unk_5B0.z = -Math_SinS(player->actor.shape.rot.y) * self->unk_5B0.x;
    self->unk_5B0.x = Math_CosS(player->actor.shape.rot.y) * self->unk_5B0.x;
    self->unk_5D4 += STEP_30FPS(self->unk_5D8);
}
}
