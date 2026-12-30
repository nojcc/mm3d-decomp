/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Raf/z_en_raf.c.
 * `this` is `self`.
 * EnRaf_Grab, with EnRaf_SetupChew inlined, which is external as in mm (symbols/removed.csv). MM3D's: FUN_004d06c0 is
 * called first (0x563140), the end of the animation is found by FUN_005a9368 at 2/3 speed (0x5631B8, 0x5631C0; mm
 * compares the frame), and EnRaf_SetupChew sets chewLimbRot for 11 limbs (0x563238; mm's 12).
 * EnRaf_Chew (FUN_0055e05c), with EnRaf_SetupThrow inlined; EnRaf_Explode is FUN_002f910c and
 * EnRaf_Throw FUN_00559398. MM3D's: FUN_004d06c0 is called first (0x55E078), the end of the animation is found by
 * FUN_005a9368 at 2/3 speed (0x55E124, 0x55E12C; mm compares the frame), FUN_004e9058 is called where mm calls
 * CollisionCheck_GreenBlood, the counts of chews are at 30 frames a second (0x55E1A0, 0x55E22C, 0x55E2B8), and so is
 * freezeTimer, 15 for mm's 10 (0x55E264, 0x55E284). The Goron's actionVar2 is 151 (0x55E1D0; mm's 1000). */
#include "game/actors/En_Raf/z_en_raf.h"

extern "C" {

void EnRaf_Grab(EnRaf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004d06c0(play);

    if ((self->grabTarget != CARNIVOROUS_LILY_GRAB_TARGET_EXPLOSIVE) && (player->stateFlags2 & PLAYER_STATE2_80) &&
        (&self->actor == player->actor.parent)) {
        Math_ApproachF(&player->actor.world.pos.x, self->actor.world.pos.x, 0.3f, 10.0f);
        Math_ApproachF(&player->actor.world.pos.y, self->actor.world.pos.y, 0.3f, 10.0f);
        Math_ApproachF(&player->actor.world.pos.z, self->actor.world.pos.z, 0.3f, 10.0f);
    }

    if (FUN_005a9368(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        EnRaf_SetupChew(self);
    }
}

void EnRaf_SetupChew(EnRaf* self) {
    s32 i;

    EnRaf_ChangeAnim(self, CARNIVOROUS_LILY_ANIM_CHEW);
    self->chewCount = 0;
    for (i = 0; i < ARRAY_COUNT(self->chewLimbRot); i++) {
        self->chewLimbRot[i].x = Rand_S16Offset(8, 8) << 8;
        self->chewLimbRot[i].y = Rand_S16Offset(8, 8) << 8;
        self->chewLimbRot[i].z = Rand_S16Offset(8, 8) << 8;
    }

    self->petalScaleType = CARNIVOROUS_LILY_PETAL_SCALE_TYPE_CHEW;
    self->action = CARNIVOROUS_LILY_ACTION_CHEW;
    self->actionFunc = FUN_0055e05c;
}

static inline void EnRaf_SetupThrow(EnRaf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnRaf_ChangeAnim(self, CARNIVOROUS_LILY_ANIM_SPIT);
    player->actor.freezeTimer = 15;
    self->petalScaleType = CARNIVOROUS_LILY_PETAL_SCALE_TYPE_IDLE_OR_THROW;
    self->action = CARNIVOROUS_LILY_ACTION_THROW;
    self->actionFunc = FUN_00559398;
}

void FUN_0055e05c(EnRaf* self, PlayState* play) {
    f32 targetChewScale;
    Player* player = GET_PLAYER(play);

    FUN_004d06c0(play);
    targetChewScale = (BREG(51) / 100.0f) + 0.2f;
    Math_ApproachF(&self->chewScale, targetChewScale, 0.2f, 0.03f);

    if ((player->stateFlags2 & PLAYER_STATE2_80) && (self->grabTarget != CARNIVOROUS_LILY_GRAB_TARGET_EXPLOSIVE) &&
        (&self->actor == player->actor.parent)) {
        Math_ApproachF(&player->actor.world.pos.x, self->actor.world.pos.x, 0.3f, 10.0f);
        Math_ApproachF(&player->actor.world.pos.y, self->actor.world.pos.y, 0.3f, 10.0f);
        Math_ApproachF(&player->actor.world.pos.z, self->actor.world.pos.z, 0.3f, 10.0f);
    }

    if (FUN_005a9368(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        if (BREG(52) == 0) {
            self->chewCount++;
        }

        Actor_PlaySfx(&self->actor, NA_SE_EN_SUISEN_EAT);
        switch (self->grabTarget) {
            case CARNIVOROUS_LILY_GRAB_TARGET_PLAYER:
                play->damagePlayer(play, -2);

                Player_PlaySfx((Player*)&self->actor, player->ageProperties->voiceSfxIdOffset + NA_SE_VO_LI_DAMAGE_S);
                FUN_004e9058(play, NULL, &player->actor.world.pos);
                if ((self->chewCount > (s32)((BREG(53) + 5) * 3.0f * 0.5f + 0.5f)) ||
                    !(player->stateFlags2 & PLAYER_STATE2_80)) {
                    player->actor.freezeTimer = 15;
                    EnRaf_SetupThrow(self, play);
                    return;
                }
                break;

            case CARNIVOROUS_LILY_GRAB_TARGET_EXPLOSIVE:
                Actor_ApplyDamage(&self->actor);
                if (self->chewCount > (s32)((BREG(54) + 4) * 3.0f * 0.5f + 0.5f)) {
                    FUN_002f910c(self, play);
                    return;
                }
                break;

            case CARNIVOROUS_LILY_GRAB_TARGET_GORON_PLAYER:
                if (self->chewCount > (s32)((BREG(54) + 4) * 3.0f * 0.5f + 0.5f)) {
                    player->actor.parent = NULL;
                    player->av2.actionVar2 = 151;
                    FUN_002f910c(self, play);
                }
                break;

            default:
                break;
        }
    }
}
}
