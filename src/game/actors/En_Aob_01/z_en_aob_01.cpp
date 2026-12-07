/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's CutsceneManager_Queue, which takes a second argument (1; include/functions.h).
 * EnAob01_Race_DogHasReachedNextCutsceneTrigger and EnAob01_Race_CurrentCutsceneHasEnded are static: MM3D inlines
 * them. */
#include "game/actors/En_Aob_01/z_en_aob_01.h"

extern "C" {

void EnAob01_Race_SkipNonRaceCutscene(EnAob01* self, PlayState* play) {
    CutsceneManager_Stop(self->csId);
    self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
    self->actionFunc = EnAob01_Race_StartCutscene;
}

static s32 EnAob01_Race_DogHasReachedNextCutsceneTrigger(EnAob01* self, PlayState* play) {
    Actor* npc = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (npc != NULL) {
        if ((npc->id == ACTOR_EN_RACEDOG) &&
            (CutsceneManager_GetCutsceneCustomValue(self->csId) == ((EnRacedog*)npc)->currentPoint)) {
            CutsceneManager_Stop(self->csId);
            self->dogToFollow = npc;
            self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            return true;
        }
        npc = npc->next;
    }

    return false;
}

static s32 EnAob01_Race_CurrentCutsceneHasEnded(EnAob01* self) {
    if ((CutsceneManager_GetLength(self->csId) > 0) && (CutsceneManager_GetCurrentCsId() != self->csId)) {
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        return true;
    }
    return false;
}

void EnAob01_Race_HandleRaceCutscene(EnAob01* self, PlayState* play) {
    if (EnAob01_Race_DogHasReachedNextCutsceneTrigger(self, play) || EnAob01_Race_CurrentCutsceneHasEnded(self)) {
        CutsceneManager_Queue(self->csId, 1);
        self->actionFunc = EnAob01_Race_StartCutscene;
    }
}
}
