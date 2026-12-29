/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_Reverse, entry 15 of the table of actions (0x67936C), with EnHorse_StartMountedIdleResetAnim and
 * EnHorse_StartReversing inlined. `this` is `self`. MM3D's: the timer's margin is 30 (0x511EDC), the turn is limited by
 * sEnHorseCsParams.turnYaw (0x511F3C), FUN_00474248 can replace the yaw (0x511FD4 to 0x512064), and the speed of the
 * animation has another factor of 1.5 (0x51208C).
 * FUN_00515f40 stands for EnHorse_StartReversingInterruptable, and the reset also clears bit 0x400 of unk_1EC. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// About 61 words off: the game has the code after the tests before them (0x511F34), and multiplies the turn by a loaded
// 1.0 (0x511F48).
static inline void EnHorse_StartMountedIdleResetAnim(EnHorse* self) {
    SkelAnime_SetCurFrame(&self->skelAnime, 0.0f);
    self->curFrame = 0.0f;
    self->unk_1EC &= ~0x400;
    EnHorse_StartMountedIdle(self);
    self->stateFlags &= ~ENHORSE_SANDDUST_SOUND;
}

static inline void EnHorse_StartReversing(EnHorse* self) {
    self->action = 15;
    self->animIndex = ENHORSE_ANIM_WALK;
    self->unk_F64 = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP, -3.0f);
}

void EnHorse_Reverse(EnHorse* self, PlayState* play) {
    f32 stickMag;
    s16 stickAngle;
    s16 turnAmount;
    Player* player = GET_PLAYER(play);

    EnHorse_PlayWalkingSound(self);
    FUN_003ede98(&self->curStick, &stickMag, &stickAngle);
    if (EnHorse_PlayerCanMove(self, play) == true) {
        if ((self->noInputTimerMax == 0) ||
            ((self->noInputTimer > 0) && (self->noInputTimer < (self->noInputTimerMax - 30)))) {
            if ((stickMag < 10.0f) && (self->noInputTimer <= 0)) {
                EnHorse_StartMountedIdleResetAnim(self);
                self->actor.speed = 0.0f;
                return;
            } else if (stickMag < 10.0f) {
                stickAngle = -0x7FFF;
            } else if (Math_CosS(stickAngle) > -0.5f) {
                self->noInputTimerMax = 0;
                EnHorse_StartMountedIdleResetAnim(self);
                self->actor.speed = 0.0f;
                return;
            }
        } else if (stickMag < 10.0f) {
            stickAngle = -0x7FFF;
        }
    } else if ((player->actor.flags & ACTOR_FLAG_TALK) || (FUN_0023d63c(play) != CS_STATE_IDLE) ||
               (CutsceneManager_GetCurrentCsId() != CS_ID_NONE) || (player->stateFlags1 & PLAYER_STATE1_20)) {
        EnHorse_StartMountedIdleResetAnim(self);
        self->actor.speed = 0.0f;
        return;
    } else {
        stickAngle = -0x7FFF;
    }

    self->actor.speed = -2.0f;
    turnAmount = -0x8000 - stickAngle;
    turnAmount = CLAMP(turnAmount, -(f32)sEnHorseCsParams.turnYaw, (f32)sEnHorseCsParams.turnYaw);
    self->actor.world.rot.y += turnAmount;

    switch (FUN_00474248(self, play)) {
        case 1:
        case 2:
            self->actor.world.rot.y = self->unk_F4C;
            break;
    }

    self->actor.shape.rot.y = self->actor.world.rot.y;

    if (self->noInputTimer > 0) {
        self->noInputTimer--;
        if (self->noInputTimer <= 0) {
            self->noInputTimerMax = 0;
        }
    }

    FUN_004f7144(&self->skelAnime, self->actor.speed * 0.5f * 1.5f * 1.5f);

    if (SkelAnime_Update(&self->skelAnime) && (self->noInputTimer <= 0) &&
        (EnHorse_PlayerCanMove(self, play) == true)) {
        if ((stickMag > 10.0f) && (Math_CosS(stickAngle) <= -0.5f)) {
            self->noInputTimerMax = 0;
            FUN_00515f40(self);
        } else if (stickMag < 10.0f) {
            self->noInputTimerMax = 0;
            EnHorse_StartMountedIdleResetAnim(self);
        } else {
            EnHorse_StartReversing(self);
        }
    }
}
#endif
}
