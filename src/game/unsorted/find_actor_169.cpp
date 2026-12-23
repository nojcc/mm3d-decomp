/* armcc 5.04 b82 matched TU. */
/* FUN_003ed57c (0x3ED57C): remembers the actor 0x169 of its own params and csId. Written from the game's code. */
#include "global.h"

struct Unk3ED57C { /* 0x000 */
    Actor actor;
    Actor* other;
    void (*unk_1FC)(Actor*, PlayState*);
};

extern "C" {

void FUN_003ed57c(Actor* thisx, PlayState* play) {
    Unk3ED57C* self = (Unk3ED57C*)thisx;
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_BG].head;

    while (actor != NULL) {
        if (actor->id != 0x169 || (thisx->params & 0xFF) != (actor->params & 0xFF) || thisx->csId != actor->csId) {
            actor = actor->next;
            continue;
        }
        self->other = actor;
        self->unk_1FC = FUN_0057d6e0;
        actor = actor->next;
    }
}
}
