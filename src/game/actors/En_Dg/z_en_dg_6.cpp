/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * EnDg_CheckForBremenMaskMarch. `this` is `self`. MM3D keeps the follower's index in the play state, and the dog barks
 * every 15 frames (mm's 10). */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off: registers.
#define ENDG_INDEX_NO_BREMEN_MASK_FOLLOWER 99

static s32 EnDg_FindFollowerForBremenMask(PlayState* play) {
    Actor* enemy = play->actorCtx.actorLists[ACTORCAT_ENEMY].head;
    f32 minDist = 9999.0f;
    f32 dist;

    while (enemy != NULL) {
        if (enemy->id == ACTOR_EN_DG) {
            if (enemy->isLockedOn) {
                play->sBremenMaskFollowerIndex = ((EnDg*)enemy)->index;
                return true;
            }

            dist = enemy->xzDistToPlayer;
            if (dist < minDist) {
                play->sBremenMaskFollowerIndex = ((EnDg*)enemy)->index;
                minDist = dist;
            }
        }

        enemy = enemy->next;
    }

    if (play->sBremenMaskFollowerIndex != ENDG_INDEX_NO_BREMEN_MASK_FOLLOWER) {
        return true;
    }

    return false;
}

void EnDg_CheckForBremenMaskMarch(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->stateFlags3 & PLAYER_STATE3_20000000) {
        if (play->sBremenMaskFollowerIndex == ENDG_INDEX_NO_BREMEN_MASK_FOLLOWER) {
            EnDg_FindFollowerForBremenMask(play);
        }

        if (self->index == play->sBremenMaskFollowerIndex) {
            if (!(self->dogFlags & DOG_FLAG_FOLLOWING_BREMEN_MASK)) {
                self->dogFlags |= DOG_FLAG_FOLLOWING_BREMEN_MASK;
                EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_WALK);
                self->actionFunc = FUN_003f88d0;
            } else if ((self->actionFunc == EnDg_ApproachPlayer) || (self->actionFunc == EnDg_SitNextToPlayer)) {
                if (DECR(self->bremenBarkTimer) == 0) {
                    self->bremenBarkTimer = 15;
                    Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
                }
            }
        }
    } else if (self->index == play->sBremenMaskFollowerIndex) {
        self->dogFlags &= ~DOG_FLAG_FOLLOWING_BREMEN_MASK;
        play->sBremenMaskFollowerIndex = ENDG_INDEX_NO_BREMEN_MASK_FOLLOWER;
        EnDg_SetupIdleMove(self, play);
        self->actionFunc = EnDg_IdleMove;
    }
}
#endif
}
