/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Tag/z_dm_tag.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/Dm_Tag/z_dm_tag.h"

extern "C" {

#ifdef NON_MATCHING
// func_80C224D8 with the helpers it inlines: 124 words off, the register allocation (the game keeps a second copy
// of `self` for the second search and saves fp and ip) and how the inlined func_80C22400 copies share their calls.
static Actor* DmTag_FindActor(DmTag* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }
        actorIter = actorIter->next;
    }
    return actorIter;
}

static s32 func_80C22400(DmTag* self, s16 csId) {
    s32 ret = false;

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(csId, 1);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        ret = true;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
    return ret;
}

static s16 func_80C2247C(DmTag* self, s32 numCutscenes) {
    s32 i;
    s16 csId = self->actor.csId;

    for (i = 0; i < numCutscenes; i++) {
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }

    return csId;
}

// MM3D clears a byte after the transition type (play->unk_C535) that mm does not have.
s32 func_80C224D8(Actor* thisx, PlayState* play) {
    DmTag* self = (DmTag*)thisx;
    Actor* sp30;
    Actor* sp2C;
    s16 csId = self->actor.csId;
    s32 ret = false;

    sp30 = DmTag_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_AN);
    sp2C = DmTag_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_AH);

    switch (self->unk_1A4) {
        case 0:
            if (func_80C22400(self, csId)) {
                if ((sp2C != NULL) && (sp2C->update != NULL)) {
                    Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), sp2C);
                }
                self->unk_1A4++;
                ret = true;
            }
            break;

        case 1:
            if ((sp30 != NULL) && (sp30->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(func_80C2247C(self, 0))),
                                      sp30);
            }
            self->unk_1A4++;
            ret = true;
            break;

        case 2:
            CutsceneManager_Stop(func_80C2247C(self, 0));
            if (func_80C22400(self, func_80C2247C(self, 1))) {
                self->unk_1A4++;
                ret = true;
            }
            break;

        case 3:
            CutsceneManager_Stop(func_80C2247C(self, 1));
            if (func_80C22400(self, func_80C2247C(self, 2))) {
                self->unk_1A4++;
                ret = true;
            }
            break;

        case 4:
            CutsceneManager_Stop(func_80C2247C(self, 2));
            if (func_80C22400(self, func_80C2247C(self, 3))) {
                self->unk_1A4++;
                ret = true;
            }
            break;

        case 5:
            CutsceneManager_Stop(func_80C2247C(self, 3));
            if (func_80C22400(self, func_80C2247C(self, 4))) {
                self->unk_1A4++;
                ret = true;
            }
            break;

        case 6:
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
            play->nextEntrance = ENTRANCE(STOCK_POT_INN, 5);
            gCommonData.nextCutsceneIndex = 0;
            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_BLACK;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK_SLOW;
            self->unk_1A4++;
            break;

        default:
            break;
    }
    return ret;
}
#endif

void func_80C229AC(DmTag* self, PlayState* play) {
    SubS_SetOfferMode(&self->unk_23C, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
}

void func_80C229FC(DmTag* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        self->actionFunc = func_80C229AC;
    }
}
}
