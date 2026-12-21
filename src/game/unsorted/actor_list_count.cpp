/* armcc 5.04 b82 matched TU. */
/* FUN_0023a764 (0x23A764): counts how often an actor appears, already initialised (init cleared), in one category's
 * list of the actor context (callers 0x22E2C4, 0x2D8874 and 0x363FC8, which passes its +0x128 actor and its category
 * byte). Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" s32 FUN_0023a764(ActorContext* actorCtx, Actor* actor, s32 category) {
    Actor* cur = actorCtx->actorLists[category].head;
    s32 count = 0;

    while (cur != NULL) {
        if ((cur == actor) && (cur->init == NULL)) {
            count++;
        }
        cur = cur->next;
    }
    return count;
}
