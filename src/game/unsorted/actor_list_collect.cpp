/* armcc 5.04 b82 matched TU. */
/* FUN_00241198: collects up to max actors of one id from a category's list into out (when given) and returns how many
 * it found. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" {

s32 FUN_00241198(ActorContext* actorCtx, s16 actorId, s32 category, Actor** out, s32 max) {
    Actor* actor = actorCtx->actorLists[category].head;
    s32 count = 0;

    while (actor != NULL) {
        if (actor->id == actorId) {
            if (out != NULL) {
                out[count] = actor;
            }
            count++;
            if (count >= max) {
                break;
            }
        }
        actor = actor->next;
    }
    return count;
}
}
