/* armcc 5.04 b82 matched TU. */
/* FUN_00555dd0 (0x555DD0): bursts into pieces at the end of its animation. Written from the game's code. */
#include "global.h"

typedef struct Unk555DD0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3D4];
    /* 0x658 */ f32 endFrame;
} Unk555DD0;

extern "C" {

void FUN_00555dd0(Unk555DD0* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->endFrame, 2.0f / 3.0f)) {
        Vec3f pos;

        Math_Vec3f_Copy(&pos, &self->actor.world.pos);
        CopyF32(&pos.y, &self->actor.floorHeight);
        Actor_PlaySfx(&self->actor, 0x10004E5);
        EffectSsHahen_SpawnBurst(play, &pos, 4.0f, 0, 10, 3, 15, -1, 10, -1);
        Actor_Kill(&self->actor);
    }
}
}
