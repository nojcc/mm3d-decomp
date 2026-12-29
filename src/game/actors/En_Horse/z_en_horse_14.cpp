/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_Frozen (its last three branches are equal in mm too, z_en_horse.c:1038-1044), with
 * EnHorse_StartMountedIdleResetAnim and EnHorse_StartGalloping inlined. `this` is `self`. MM3D's: params 11 first waits
 * while the first byte of sEnHorseCsParams counts down (0x4F4B30 to 0x4F4B4C), the cutscene's state comes from
 * FUN_0023d63c (0x4F4B5C), params is cleared unless it is 11 (0x4F4B1C), the gallop after a trot is animation 8 with no
 * morph (0x4F4B90 to 0x4F4BB8) and plays at 1.5 (0x4F4BEC), and the mounted idle also clears the actor's
 * curFrame (0x4F4AF8) and a bit of unk_1EC.
 * EnHorse_MountedIdleWhinnying (entry 8 of the action table, 0x67938C), with EnHorse_StartWalkingFromIdle inlined: the
 * stick is read by FUN_003ede98, and FUN_00515f40 and FUN_00515590 are called to reverse and to turn (0x50C4B4,
 * 0x50C4E4). MM3D's EnHorse_StartWalkingFromIdle starts the walk's animation only if one of the two flags is set
 * (0x50C508), and otherwise sets the timers and the action alone (0x50C51C to 0x50C53C); its wait
 * timer is 12 (0x50C520; mm's 8). The end of the animation clears curFrame too (0x50C564). EnHorse_MountedRearing is
 * NON_MATCHING: see the comment on it. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

static inline void EnHorse_StartGalloping(EnHorse* self) {
    f32 morphFrames;

    self->action = 12;
    if (self->animIndex == ENHORSE_ANIM_TROT) {
        self->animIndex = 8;
        morphFrames = 0.0f;
    } else {
        self->animIndex = ENHORSE_ANIM_GALLOP;
        morphFrames = -3.0f;
    }
    self->unk_230 = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                 morphFrames);
}

static inline void EnHorse_StartMountedIdleResetAnim(EnHorse* self) {
    SkelAnime_SetCurFrame(&self->skelAnime, 0.0f);
    self->curFrame = 0.0f;
    self->unk_1EC &= ~0x400;
    EnHorse_StartMountedIdle(self);
    self->stateFlags &= ~ENHORSE_SANDDUST_SOUND;
}

static inline void EnHorse_ChangeIdleAnimation(EnHorse* self, u8 animIndex, f32 morphFrames) {
    EnHorse_PlayIdleAnimation(self, animIndex, morphFrames, self->curFrame);
}

void EnHorse_Frozen(EnHorse* self, PlayState* play) {
    self->actor.speed = 0.0f;
    self->noInputTimer--;
    if (self->noInputTimer < 0) {
        self->collider1.base.ocFlags1 |= OC1_ON;
        self->collider2.base.ocFlags1 |= OC1_ON;
        self->colliderJntSph.base.ocFlags1 |= OC1_ON;
        if (self->playerControlled == true) {
            self->stateFlags &= ~(1 << 7);
            if (self->actor.params == 6) {
                EnHorse_StartMountedIdleResetAnim(self);
            } else if (self->actor.params == 11) {
                if (sEnHorseCsParams.unk_00 > 0) {
                    sEnHorseCsParams.unk_00--;
                    return;
                }
                sEnHorseCsParams.unk_00 = 1;
                self->actor.params = 7;
                if (FUN_0023d63c(play) != CS_STATE_IDLE) {
                    EnHorse_StartMountedIdle(self);
                } else {
                    self->actor.speed = 8.0f;
                    EnHorse_StartGalloping(self);
                }
            } else if (self->prevAction == 2) {
                EnHorse_StartMountedIdle(self);
            } else {
                EnHorse_StartMountedIdleResetAnim(self);
            }

            if (self->actor.params != 11) {
                self->actor.params = 0;
            }
        } else if (self->prevAction == ENHORSE_ACTION_MOUNTED_IDLE) {
            EnHorse_ChangeIdleAnimation(self, ENHORSE_ANIM_IDLE, 0.0f);
        } else if (self->prevAction == 8) {
            EnHorse_ChangeIdleAnimation(self, ENHORSE_ANIM_IDLE, 0.0f);
        } else {
            EnHorse_ChangeIdleAnimation(self, ENHORSE_ANIM_IDLE, 0.0f);
        }
    }
}

static inline void EnHorse_StartWalkingFromIdle(EnHorse* self) {
    if (!(self->stateFlags & 0x100) && !(self->stateFlags & 0x200)) {
        self->stateFlags |= 0x200;
        self->unk_10FA = 12;
        self->noInputTimer = 0;
        self->noInputTimerMax = 0;
        self->action = 10;
        self->unk_F64 = 0;
    } else {
        self->unk_10FA = 0;
        FUN_0051236c(self);
    }
}

void EnHorse_MountedIdleWhinnying(EnHorse* self, PlayState* play) {
    f32 stickMag;
    s16 stickAngle = 0;

    self->actor.speed = 0.0f;
    FUN_003ede98(&self->curStick, &stickMag, &stickAngle);
    if (stickMag > 10.0f) {
        if (EnHorse_PlayerCanMove(self, play) == true) {
            if (Math_CosS(stickAngle) <= -0.5f) {
                FUN_00515f40(self);
            } else if (Math_CosS(stickAngle) <= 0.7071f) {
                FUN_00515590(self);
            } else {
                EnHorse_StartWalkingFromIdle(self);
            }
        } else if (self->unk_3EC != self->actor.world.rot.y) {
            FUN_00515590(self);
        }
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        EnHorse_StartMountedIdleResetAnim(self);
    }
}

#ifdef NON_MATCHING
// MM3D's: the stick is read by FUN_003ede98, nothing rumbles, the sound is at world.pos (0x510494), and FUN_00515f40 is
// called to reverse (0x510610). Both arms of the sound are equal in mm too. 24 words off: the registers of
// the flags' tests.
static inline void EnHorse_StartWalking(EnHorse* self) {
    self->action = 10;
    self->unk_F64 = 0;
    self->animIndex = ENHORSE_ANIM_WALK;
    self->unk_10FA = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][4]), ANIMMODE_ONCE, -3.0f);
}

static inline void EnHorse_StartReversing(EnHorse* self) {
    self->action = 15;
    self->animIndex = ENHORSE_ANIM_WALK;
    self->unk_F64 = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP, -3.0f);
}

void EnHorse_MountedRearing(EnHorse* self, PlayState* play) {
    f32 stickMag;
    s16 stickAngle;

    self->actor.speed = 0.0f;
    if (self->curFrame > 25.0f) {
        if (!(self->stateFlags & (1 << 11))) {
            self->stateFlags |= (1 << 11);
            if (self->type == HORSE_TYPE_2) {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x1000281);
            } else {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x1000281);
            }
        }
    }

    FUN_003ede98(&self->curStick, &stickMag, &stickAngle);

    if (SkelAnime_Update(&self->skelAnime)) {
        if (EnHorse_PlayerCanMove(self, play) == true) {
            if (self->stateFlags & (1 << 4)) {
                self->noInputTimer = 100;
                self->noInputTimerMax = 100;
                self->stateFlags &= ~(1 << 4);
                EnHorse_StartReversing(self);
            } else if (self->stateFlags & (1 << 5)) {
                self->noInputTimer = 100;
                self->noInputTimerMax = 100;
                self->stateFlags &= ~(1 << 5);
                EnHorse_StartWalking(self);
            } else if (Math_CosS(stickAngle) <= -0.5f) {
                FUN_00515f40(self);
            } else {
                EnHorse_StartMountedIdleResetAnim(self);
            }
        } else {
            EnHorse_StartMountedIdleResetAnim(self);
        }
    }
}
#endif
}
