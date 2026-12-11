/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and the parameter, which is declared as the EnElfgrp it is rather than cast from Actor; the sound id
 * is MM3D's, which already has SFX_FLAG off (include/z3Dsfx.h). func_80A3A274 (NON_MATCHING) inlines
 * EnElfgrp_SetFountainFairiesCount and EnElfgrp_SummonStrayFairies (static), and passes MM3D's STRAY_FAIRY_TOTAL, 20.
 */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

extern "C" {

void EnElfgrp_Update(EnElfgrp* self, PlayState* play) {
    self->actionFunc(self, play);
    if (self->stateFlags & ELFGRP_STATE_3) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_FAIRY_GROUP_FRY);
    }
    if (self->timer != 0) {
        self->timer--;
    }
}

void func_80A3A484(EnElfgrp* self, PlayState* play) {
    if (self->timer == 0) {
        self->actionFunc = func_80A3A0F4;
        self->timer = 45;
    }
}

void func_80A3A0AC(EnElfgrp* self, PlayState* play) {
    if (!Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_100)) {
        self->actionFunc = EnElfgrp_DoNothing;
        CutsceneManager_Stop(self->actor.csId);
    }
}
#ifdef NON_MATCHING
// 36 words off (two words longer): in the inlined EnElfgrp_SetFountainFairiesCount the game sets up newCount (20)
// before the type test and keeps gCommonData in ip; armcc allocates the shift and the base differently.
static void EnElfgrp_SetFountainFairiesCount(PlayState* play, s32 type, s32 newCount) {
    if ((type < ENELFGRP_TYPE_MAGIC) || (type > ENELFGRP_TYPE_KINDNESS) ||
        (newCount < (STRAY_FAIRY_TOTAL - STRAY_FAIRY_SCATTERED_TOTAL)) || (newCount > STRAY_FAIRY_TOTAL)) {
        return;
    }

    if (type == ENELFGRP_TYPE_MAGIC) {
        if (newCount == STRAY_FAIRY_TOTAL) {
            gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 |= 1;
        } else {
            gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 &= ~1;
        }
    } else {
        gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 &= ~(0x1F << ((type * 5) - 4));
        gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 |= newCount << ((type * 5) - 4);
    }
}

static s32 EnElfgrp_SummonStrayFairies(PlayState* play) {
    Actor* itemAction = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;
    EnElforg* strayFairy;

    while (itemAction != NULL) {
        if ((itemAction->id != ACTOR_EN_ELFORG) ||
            ((STRAY_FAIRY_TYPE(itemAction) != STRAY_FAIRY_TYPE_FAIRY_FOUNTAIN) &&
             (STRAY_FAIRY_TYPE(itemAction) != STRAY_FAIRY_TYPE_RETURNING_TO_FOUNTAIN))) {
            itemAction = itemAction->next;
            continue;
        }

        strayFairy = (EnElforg*)itemAction;
        if (!(strayFairy->strayFairyFlags & STRAY_FAIRY_FLAG_MOVES_QUICKLY_TO_HOME)) {
            strayFairy->strayFairyFlags |= STRAY_FAIRY_FLAG_MOVES_QUICKLY_TO_HOME;
        }
        itemAction = itemAction->next;
    }

    return 0;
}

void func_80A3A274(EnElfgrp* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_100)) {
        if (self->stateFlags & ELFGRP_STATE_0) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_CHIBI_FAIRY_HEAL);
        }

        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_100)]->id) {
            case 2:
                if (!(self->stateFlags & ELFGRP_STATE_0)) {
                    if (self->type == ENELFGRP_TYPE_MAGIC) { // Clock Town
                        EnElfgrp_SpawnStrayFairies(self, play, 1, SPAWNED_STRAY_FAIRY_TYPE_RETURNING);
                    } else {
                        EnElfgrp_SpawnStrayFairies(self, play, EnElfgrp_GetHeldFairiesCount(play, self->type),
                                                   SPAWNED_STRAY_FAIRY_TYPE_RETURNING);
                    }
                    self->stateFlags |= ELFGRP_STATE_0;
                    EnElfgrp_SetFountainFairiesCount(play, self->type, STRAY_FAIRY_TOTAL);
                }
                break;

            case 3:
                EnElfgrp_SummonStrayFairies(play);
                self->actionFunc = func_80A3A210;
                self->timer = 90;
                break;

            default:
                break;
        }
    }
}
#endif

void func_80A3A398(EnElfgrp* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = func_80A3A274;
        Flags_UnsetSwitch(play, ENELFGRP_GET_SWITCH_FLAG_PARAMS(&self->actor));

        if (self->stateFlags & ELFGRP_STATE_1) {
            Item_Give(play, ITEM_MASK_GREAT_FAIRY);
        }

        if (self->stateFlags & ELFGRP_STATE_2) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_GREAT_SPIN_ATTACK);
        }

        if (self->stateFlags & ELFGRP_STATE_4) {
            Item_Give(play, ITEM_SWORD_GREAT_FAIRY);
        }

        self->stateFlags &= ~ELFGRP_STATE_3;
    } else if (self->actor.xzDistToPlayer < 350.0f) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#ifdef NON_MATCHING
// 2 words off: the game loads func_80A3A4AC into r1 for its store, r0 here.
void func_80A3A520(EnElfgrp* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103)) {
        self->actionFunc = EnElfgrp_DoNothing;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = func_80A3A4AC;
        Flags_SetSwitch(play, ENELFGRP_GET_SWITCH_FLAG_PARAMS(&self->actor));

        if (self->stateFlags & ELFGRP_STATE_1) {
            Item_Give(play, ITEM_MASK_GREAT_FAIRY);
        }

        if (ENELFGRP_GET_SWITCHFLAG_ROT(&self->actor) != 0) {
            Flags_SetSwitch(play, ENELFGRP_GET_SWITCHFLAG_ROT(&self->actor));
        }
    } else if (self->actor.xzDistToPlayer < 350.0f) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
