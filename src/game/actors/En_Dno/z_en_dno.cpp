/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the reach of the item offer,
 * which is 120.0f in MM3D (60.0f in mm). func_80A71B68 is mm's body: the Sonata quest bit is gBitFlags[6] and the
 * week-event test is byte 27, mask 1. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

void func_80A72BA4(EnDno* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = func_80A72598;
    } else {
        Actor_OfferGetItem(&self->actor, play, self->getItemId, 120.0f, 120.0f);
    }
}

void func_80A71B68(EnDno* self, PlayState* play) {
    self->unk_452 = 0;
    self->actor.textId = 0;
    if (CHECK_QUEST_ITEM(QUEST_SONG_SONATA)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_27_01)) {
            if (!(self->unk_3B0 & 0x20)) {
                SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_PRAYER_LOOP,
                                                &self->animIndex);
                self->actor.shape.rot.y = Actor_WorldYawTowardActor(&self->actor, self->unk_460);
            }
        } else {
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_IDLE,
                                            &self->animIndex);
        }
    } else {
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_IDLE, &self->animIndex);
    }
    self->actionFunc = func_80A71C3C;
}

#ifdef NON_MATCHING
// 28 words off: the game reads skelAnime.unk_3C.endFrame through the skeleton's address in r0 (add r0, r4, #0x1FC) and
// holds play and &animIndex in the other of r7 and r8.
void func_80A732C8(EnDno* self, PlayState* play) {
    s32 pad;

    if (self->unk_44E == 0) {
        if (Math_ScaledStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0x71C)) {
            self->unk_3B0 |= 4;
            self->unk_44E = 3;
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_CLOSE_PARASOL,
                                            &self->animIndex);
        }
    } else if (self->unk_44E == 3) {
        if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_IDLE_WITH_CANDLE,
                                            &self->animIndex);
            func_80A72438(self, play);
        } else {
            if (FUN_004ab850(&self->skelAnime) >= 20.0f) {
                Math_SmoothStepToF(&self->unk_454, 0.0f, 1.0f, 0.125f, 0.01f);
            }

            if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3.0f)) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_CLOSE_AMBRELLA);
                self->unk_452 = 4;
            } else if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
                self->unk_452 = 3;
            }
        }
    }
    Actor_MoveWithGravity(&self->actor);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game loads actorPath->rotToCurPoint.x before thisx->world.rot.x; armcc loads them the other way.
// MM3D computes both step amounts before the first Math_ScaledStepToS (mm: the second between the calls).
s32 EnDno_ActorPathing_UpdateActorInfo(PlayState* play, ActorPathing* actorPath) {
    Actor* thisx = actorPath->actor;
    s32 pad;
    s32 ret = false;
    f32 sp38;
    s32 temp_v0_2;
    s32 sp2C;

    thisx->gravity = 0.0f;
    if (((s16)(thisx->yawTowardsPlayer - thisx->world.rot.y) <= 0x4000) &&
        ((s16)(thisx->yawTowardsPlayer - thisx->world.rot.y) >= -0x4000)) {
        Math_SmoothStepToF(&thisx->speed, 15.0f, 0.8f, 1.0f, 0.01f);
    } else {
        if (thisx->xzDistToPlayer <= 80.0f) {
            Math_SmoothStepToF(&thisx->speed, 8.0f, 0.5f, 0.5f, 0.01f);
        } else if (thisx->xzDistToPlayer <= 360.0f) {
            Math_SmoothStepToF(&thisx->speed, 7.0f, 0.5f, 0.5f, 0.01f);
        } else {
            Math_SmoothStepToF(&thisx->speed, 3.5f, 0.5f, 0.5f, 0.01f);
        }
    }

    if (actorPath->distSqToCurPoint < SQ(thisx->speed)) {
        ret = true;
    } else {
        sp38 = thisx->speed / sqrtf(actorPath->distSqToCurPointXZ);
        temp_v0_2 = (s32)(ABS(actorPath->rotToCurPoint.x - thisx->world.rot.x) * sp38) + 0x71C;
        sp2C = (s32)(ABS(actorPath->rotToCurPoint.y - thisx->world.rot.y) * sp38) + 0x71C;

        Math_ScaledStepToS(&thisx->world.rot.x, actorPath->rotToCurPoint.x, temp_v0_2);
        Math_ScaledStepToS(&thisx->world.rot.y, actorPath->rotToCurPoint.y, sp2C);
    }

    return ret;
}
#endif

#ifdef NON_MATCHING
// 11 words off: armcc swaps r7 and r8 (&animIndex and the cue's channel slot) and orders the moves before the
// actionFunc call differently. MM3D's func_80A73408 (static: inlined) stores the cue id once it changes, compares it
// the other way round, and checks the end frame with FUN_004cfac0; EnDno_Update drops Actor_SetFocus and clears the
// race's switch flag while the player has PLAYER_STATE1_1.
static void func_80A73408(EnDno* self, PlayState* play) {
    s32 nextAnimIndex;
    u8 changeAnim = true;
    s32 cueChannel;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_475)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_475);
        if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 1:
                    nextAnimIndex = EN_DNO_ANIM_IDLE;
                    break;

                case 2:
                    nextAnimIndex = EN_DNO_ANIM_SHOCK_START;
                    break;

                default:
                    nextAnimIndex = EN_DNO_ANIM_START_RACE_START;
                    changeAnim = false;
                    break;
            }

            if (changeAnim) {
                SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, nextAnimIndex,
                                                &self->animIndex);
            }
            self->cueId = play->csCtx.actorCues[cueChannel]->id;
        }
        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        switch (self->animIndex) {
            case EN_DNO_ANIM_SHOCK_START:
                SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_SHOCK_LOOP,
                                                &self->animIndex);
                break;

            default:
                break;
        }
    }
}

void EnDno_Update(Actor* thisx, PlayState* play) {
    EnDno* self = (EnDno*)thisx;
    s32 pad;

    FUN_004cfab0(&self->skelAnime);
    func_80A73408(self, play);
    self->actionFunc(self, play);
    if (self->unk_3B0 & 4) {
        Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    }
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if (GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_1) {
        Flags_UnsetSwitch(play, EN_DNO_GET_RACE_STARTED_SWITCH_FLAG(&self->actor));
    }
}
#endif
}
