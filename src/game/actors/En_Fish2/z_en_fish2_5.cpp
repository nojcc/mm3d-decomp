/* armcc 5.04 b82 matched TU. */
/* FUN_003bd64c (0x3BD64C): looks for the other fish. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

void FUN_003bd64c(EnFish2* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (actor != NULL) {
        if (actor->id == ACTOR_EN_FISH2 && actor != &self->actor) {
            self->unk_350 = actor;
            play->unk_CE4C = 1;
            self->unk_2B0 = 1;
            EnFish2_ChangeAnim(self, FISH2_ANIM_0);
            self->actionFunc = FUN_002a9a60;
            return;
        }
        actor = actor->next;
    }
}
}
