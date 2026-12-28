/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ruppecrow/z_en_ruppecrow.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the frame counter MM3D keeps in
 * PlayState (play->frames for mm's play->state.frames) and MM3D's extra call arguments (CutsceneManager_Queue's 1,
 * func_800B3030's 11). EnRuppecrow_ShatterIce and EnRuppecrow_CheckPlayedMatchingSong are static: MM3D inlines them.
 * MM3D's steps are scaled to 30 frames a second:
 * - EnRuppecrow_HandleSong: yOffset steps by 0xAAB (mm's 0x1000) and the cry plays every 65 frames (mm's 43).
 * - EnRuppecrow_FlyToDespawn: yOffset steps by 0x555 (mm's 0x800) and the cry plays every 65 frames (mm's 43).
 * - EnRuppecrow_FallToDespawn: colorFilterTimer is set to 60 (mm's 40) and shape.rot.z steps by 0xFAB (mm's
 *   0x1780).
 * FUN_0045e008 and FUN_004a48b4 are mm's EnRuppecrow_Destroy and EnRuppecrow_Draw by the destroy and draw slots of
 * the actor's profile (0x6828F4). The destroy also frees the skeleton (FUN_001fd148). The draw has no
 * Gfx_SetupDL25_Opa and calls SkelAnime_DrawOpa where mm calls SkelAnime_DrawFlexOpa. */
#include "game/actors/En_Ruppecrow/z_en_ruppecrow.h"

extern "C" {

static void EnRuppecrow_ShatterIce(EnRuppecrow* self, PlayState* play) {
    if (self->currentEffect == ENRUPPECROW_EFFECT_ICE) {
        self->currentEffect = ENRUPPECROW_EFFECT_NONE;
        self->unk_2C8 = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, ENRUPPECROW_BODYPART_MAX, 0x2, 0.2f, 0.2f);
    }
}

static s32 EnRuppecrow_CheckPlayedMatchingSong(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        switch (player->transformation) {
            case PLAYER_FORM_DEKU:
                if (play->msgCtx.lastPlayedSong == OCARINA_SONG_SONATA) {
                    return true;
                }
                break;

            case PLAYER_FORM_GORON:
                if (play->msgCtx.lastPlayedSong == OCARINA_SONG_GORON_LULLABY) {
                    return true;
                }
                break;

            case PLAYER_FORM_ZORA:
                if (play->msgCtx.lastPlayedSong == OCARINA_SONG_NEW_WAVE) {
                    return true;
                }
                break;

            case PLAYER_FORM_HUMAN:
                if (play->msgCtx.lastPlayedSong == OCARINA_SONG_SONATA) {
                    return true;
                } else if (play->msgCtx.lastPlayedSong == OCARINA_SONG_GORON_LULLABY) {
                    return true;
                } else if (play->msgCtx.lastPlayedSong == OCARINA_SONG_NEW_WAVE) {
                    return true;
                }
                break;

            default:
                break;
        }
    }

    return false;
}

void EnRuppecrow_HandleSong(EnRuppecrow* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnRuppecrow_UpdatePosition(self, play);
    if ((self->actor.xzDistToPlayer < 1000.0f) && EnRuppecrow_CheckPlayedMatchingSong(play)) {
        // If Link is in front, the guay will turn around and go the other way
        if (Actor_IsFacingPlayer(&self->actor, 0x4000)) {
            self->isGoingCounterClockwise |= 1;
            if (self->currentPoint > 0) {
                self->currentPoint--;
            } else {
                self->currentPoint = self->path->count - 1;
            }
        }

        CutsceneManager_Queue(self->actor.csId, 1);
        self->actionFunc = EnRuppecrow_HandleSongCutscene;
    }

    if (player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) {
        Math_ApproachF(&self->actor.speed, 0.0f, 0.1f, 1.0f);
    } else {
        Math_ApproachF(&self->actor.speed, 6.0f, 0.1f, 0.1f);
    }

    Actor_MoveWithoutGravity(&self->actor);
    self->yOffset += 0xAAB;
    self->actor.shape.yOffset = Math_SinS(self->yOffset) * 500.0f;

    if ((play->frames % 65) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_KAICHO_CRY);
    }
}

void EnRuppecrow_FlyToDespawn(EnRuppecrow* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.world.rot.y *= -0x1;
    }

    Math_ApproachF(&self->actor.speed, self->speedModifier, 0.1f, 0.1f);
    Math_ApproachF(&self->actor.velocity.y, 3.0f, 0.2f, 0.5f);

    if ((self->actor.world.pos.y > 1000.0f) || (self->actor.xzDistToPlayer > 2000.0f)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->yOffset += 0x555;
    self->actor.shape.yOffset = Math_SinS(self->yOffset) * 500.0f;

    Actor_MoveWithGravity(&self->actor);

    if ((play->frames % 65) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_KAICHO_CRY);
    }
}

void EnRuppecrow_FallToDespawn(EnRuppecrow* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);

    if (self->currentEffect != ENRUPPECROW_EFFECT_ICE) {
        Math_StepToF(&self->unk_2C8, 0.0f, 0.05f);
        self->unk_2CC = (self->unk_2C8 + 1.0f) * 0.25f;
        self->unk_2CC = CLAMP_MAX(self->unk_2CC, 0.5f);
    } else if (!Math_StepToF(&self->iceSfxTimer, 0.5f, 0.0125f)) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_FREEZE);
    }

    self->actor.colorFilterTimer = 60;
    if (!(self->actor.flags & ACTOR_FLAG_ATTACHED_TO_ARROW)) {
        if (self->currentEffect != ENRUPPECROW_EFFECT_ICE) {
            Math_ScaledStepToS(&self->actor.shape.rot.x, 0x4000, 0x200);
            self->actor.shape.rot.z += 0xFAB;
        }

        if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->actor.floorHeight == BGCHECK_Y_MIN)) {
            EnRuppecrow_ShatterIce(self, play);
            func_800B3030(play, &self->actor.world.pos, &gZeroVec3f, &gZeroVec3f, (self->actor.scale.x * 10000.0f), 0,
                          0, 11);

            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 0xB, NA_SE_EN_EXTINCT);
            Actor_Kill(&self->actor);
            return;
        }
    }

    Actor_MoveWithGravity(&self->actor);
}

void FUN_0045e008(Actor* thisx, PlayState* play) {
    EnRuppecrow* self = (EnRuppecrow*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void FUN_004a48b4(Actor* thisx, PlayState* play) {
    EnRuppecrow* self = (EnRuppecrow*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}
}
