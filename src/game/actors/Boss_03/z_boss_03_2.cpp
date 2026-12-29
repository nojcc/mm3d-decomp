/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_03/z_boss_03.c.
 * FUN_0054d2dc, mm's Boss03_Charge, the action set at 0x338158. `this` is `self`. MM3D's: FUN_003ee464 steers
 * (0x54D374), the jump onto the platform is taken between 552 and 632 from the center (0x54D390 to 0x54D400), and the
 * player is shaken by a camera quake (0x54D474 to 0x54D500). */
#include "game/actors/Boss_03/z_boss_03.h"
#include "z3Dquake.h"

extern "C" {

#ifdef NON_MATCHING
// 8 words off: the float registers of the three differences (0x54D308).
void FUN_0054d2dc(Boss03* self, PlayState* play) {
    f32 xDiff;
    f32 yDiff;
    f32 zDiff;
    Player* player = GET_PLAYER(play);

    FUN_004f6d58(&self->actor.world.pos, 0x10009C8);

    xDiff = self->unk_A2C.x - self->actor.world.pos.x;
    yDiff = (self->unk_A2C.y - self->actor.world.pos.y) - 50.0f;
    zDiff = self->unk_A2C.z - self->actor.world.pos.z;

    FUN_003ee464(self, Math_Atan2S_XY(sqrtf(SQ(xDiff) + SQ(zDiff)), -yDiff), Math_Atan2S_XY(zDiff, xDiff), 10, 1.0f, 1);
    FUN_004b15ec(&self->actor);

    if (self->actor.speed >= 20.0f) {
        if ((SQXZ(self->actor.world.pos) >= SQ(552.0f)) && (SQXZ(self->actor.world.pos) <= SQ(632.0f))) {
            self->actionFunc = FUN_0055b398;
            self->actor.gravity = -2.0f;
            self->actor.velocity.y = 45.0f;
            self->actor.speed = 22.5f;
            self->unk_A19 = 1;
            FUN_00548bec(self, 1);
            FUN_004f6d58(&self->actor.world.pos, 0x10009C3);
            FUN_0028a2f0(self, 1);
            self->unk_A1D = 27;
            return;
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            Audio_PlaySfx(NA_SE_IT_BIG_BOMB_EXPLOSION);
            Actor_RequestQuakeAndRumble(&self->actor, play, 20, 15);
            Actor_Spawn(&play->actorCtx, play, ACTOR_EN_WATER_EFFECT, 0.0f, self->waterHeight, 0.0f, 0, 0, 0x96,
                        ENWATEREFFECT_TYPE_GYORG_SHOCKWAVE, 1);

            if (((player->actor.floorBgId == BGCHECK_SCENE) || (player->actor.floorBgId == self->unk_F0C->bgId)) &&
                (player->actor.world.pos.y > self->waterHeight) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
                s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_4);

                if (quakeIndex != 0) {
                    Quake_SetSpeed(quakeIndex, 10000);
                    Quake_SetPerturbations(quakeIndex, 5, 1, 1, 15);
                    Quake_SetDuration(quakeIndex, 30);
                }
            }

            FUN_00309e28(self, play, 1, -1);
        }
    }
}
#endif
}
