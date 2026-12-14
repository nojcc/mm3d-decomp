/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c.
 * Actor_ChangeFocus in its own unit. `this` is `self`. */
#include "global.h"

extern "C" {

s32 Actor_ChangeFocus(Actor* actor1, PlayState* play, Actor* actor2) {
    Player* player = GET_PLAYER(play);
    Actor* talkActor = player->talkActor;

    if ((player->actor.flags & ACTOR_FLAG_TALK) && (talkActor != NULL)) {
        player->talkActor = actor2;
        player->focusActor = actor2;
        return true;
    }
    return false;
}
}
