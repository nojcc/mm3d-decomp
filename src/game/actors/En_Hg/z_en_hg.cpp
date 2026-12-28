/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player. EnHg_HandleCutscene changes animation through MM3D's
 * Actor_ChangeAnimationByInfo with the actor first (FUN_0043f6ec), checks the end frame with FUN_0022dc60(skel,
 * endFrame, 2/3), and compares the cue id the other way round; EnHg_SetupWait is static (MM3D inlines it).
 * FUN_002df7c0 is mm's EnHg_Destroy, the destroy slot of the profile at 0x6789B0; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2DF7D8). */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

void FUN_002df7c0(Actor* thisx, PlayState* play) {
    EnHg* self = (EnHg*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void EnHg_ChasePlayerWait(EnHg* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if (Math_Vec3f_DistXZ(&player->world.pos, &self->actor.home.pos) < 200.0f) {
        EnHg_SetupChasePlayer(self);
    }
}

static void EnHg_SetupWait(EnHg* self) {
    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
    self->actionFunc = EnHg_Wait;
}

void EnHg_HandleCutscene(EnHg* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_484)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_484);

        if (play->csCtx.actorCues[cueChannel]->id != self->csIdList[3]) {
            self->csIdList[3] = play->csCtx.actorCues[cueChannel]->id;
            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 1:
                    self->animIndex = HG_ANIM_IDLE;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
                    break;

                case 2:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_LEAN_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_LEAN_FORWARD);
                    break;

                case 3:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_CURL_UP;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_CURL_UP);
                    break;

                case 4:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_PANIC;
                    if ((self->csIdIndex == HG_CS_GET_MASK) || (self->csIdIndex == HG_CS_SONG_OF_HEALING)) {
                        Audio_PlaySfx_2(NA_SE_EN_HALF_REDEAD_TRANS);
                    }
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_PANIC);
                    break;

                case 5:
                    self->animIndex = HG_ANIM_LURCH_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_LURCH_FORWARD);
                    break;

                case 6:
                    SET_WEEKEVENTREG(WEEKEVENTREG_75_20);
                    Actor_Kill(&self->actor);
                    break;

                default:
                    break;
            }
        } else if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            switch (self->animIndex) {
                case HG_ANIM_LEAN_FORWARD:
                    self->animIndex = HG_ANIM_REACH_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_REACH_FORWARD);
                    break;

                case HG_ANIM_CURL_UP:
                    self->animIndex = HG_ANIM_CROUCHED_PANIC;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_CROUCHED_PANIC);
                    break;

                default:
                    break;
            }
        }

        switch (self->animIndex) {
            case HG_ANIM_LEAN_FORWARD:
            case HG_ANIM_REACH_FORWARD:
                Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_LOOP_FLAGGED);
                break;

            case HG_ANIM_CURL_UP:
            case HG_ANIM_CROUCHED_PANIC:
                Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_SCREAME_FLAGGED);
                break;

            case HG_ANIM_PANIC:
                if ((self->csIdIndex == HG_CS_FIRST_ENCOUNTER) || (self->csIdIndex == HG_CS_SUBSEQUENT_ENCOUNTER)) {
                    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_SCREAME_FLAGGED);
                }
                break;

            default:
                break;
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        return;

    } else if (play->csCtx.state == CS_STATE_IDLE) {
        EnHg_SetupWait(self);
    }

    self->csIdList[3] = 99;
}
}
