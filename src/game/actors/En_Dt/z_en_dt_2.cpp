/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dt/z_en_dt.c.
 * EnDt_SetupCutsceneNpcs, in its own unit so the matched functions in z_en_dt.cpp stay as they are.
 * `this` is `self`. The two npc ids are 0x1FA and 0x1FB. */
#include "game/actors/En_Dt/z_en_dt.h"

#define ACTOR_EN_MUTO 0x1FA
#define ACTOR_EN_BAISEN 0x1FB

extern "C" {

void EnDt_SetupCutsceneNpcs(EnDt* self, PlayState* play) {
    Actor* npc = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (npc != NULL) {
        if (npc->id == ACTOR_EN_MUTO) {
            self->npcEnMuto = npc;
        } else if (npc->id == ACTOR_EN_BAISEN) {
            self->npcEnBaisen = npc;
        }
        npc = npc->next;
    }

    EnDt_SetupRegularState(self, play);
}
}
