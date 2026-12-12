/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_GoronShrineCheer in its own unit. EnJg_GetShrineGoronToFocusOn is inlined. IsNext's second
 * argument is 0, Queue's is 1, and the cutscene is started with CutsceneManager_Start.
 * The shrine Goron is actor id 0x1D1 (mm's ACTOR_EN_S_GORO) in the NPC list, and its type is params & 0xF. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#define ACTOR_EN_S_GORO 0x1D1
#define EN_S_GORO_GET_MAIN_TYPE(actor) ((actor)->params & 0xF)

static Actor* EnJg_GetShrineGoronToFocusOn(PlayState* play, u8 focusedShrineGoronParam) {
    Actor* actorIterator = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (actorIterator != NULL) {
        if ((actorIterator->id == ACTOR_EN_S_GORO) &&
            (EN_S_GORO_GET_MAIN_TYPE(actorIterator) == focusedShrineGoronParam)) {
            return actorIterator;
        }
        actorIterator = actorIterator->next;
    }
    return NULL;
}

void EnJg_GoronShrineCheer(EnJg* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        switch (self->textId) {
            case 0xDD0:
            case 0xDD2:
            case 0xDD3:
            case 0xDD4:
            case 0xDD6:
                self->shrineGoron = EnJg_GetShrineGoronToFocusOn(play, self->focusedShrineGoronParam);
                CutsceneManager_Start(self->csId, self->shrineGoron);
                Camera_SetTargetActor(play->cameraPtrs[CAM_ID_MAIN], self->shrineGoron);
                break;

            default:
                CutsceneManager_Start(self->csId, &self->actor);
                Camera_SetTargetActor(play->cameraPtrs[CAM_ID_MAIN], self->shrineGoron);
                break;
        }
        self->actionFunc = EnJg_GoronShrineTalk;
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            if (self->focusedShrineGoronParam == 10) {
                self->actionFunc = EnJg_GoronShrineTalk;
            } else {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
        }
        CutsceneManager_Queue(self->csId, 1);
    }
}
}
