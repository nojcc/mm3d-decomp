/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_SpawnTransitionActors. MM3D's: the count is read again for each entry (0x236F1C), the params of actors 5 and
 * 0x17 keep bit 15 (0x236E9C to 0x236EC0), and Actor_SpawnAsChildAndCutscene takes one more argument, 1 (0x236EC4). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 70 words off, registers: the game keeps the play state on the stack (0x236DE8).
void Actor_SpawnTransitionActors(PlayState* play, ActorContext* actorCtx) {
    TransitionActorEntry* transitionActorList = play->transitionActors.list;
    s32 i;

    for (i = 0; i < play->transitionActors.count; transitionActorList++, i++) {
        if (transitionActorList->id >= 0) {
            if (((transitionActorList->sides[0].room >= 0) &&
                 ((play->roomNum == transitionActorList->sides[0].room) ||
                  (play->prevRoomNum == transitionActorList->sides[0].room))) ||
                ((transitionActorList->sides[1].room >= 0) &&
                 ((play->roomNum == transitionActorList->sides[1].room) ||
                  (play->prevRoomNum == transitionActorList->sides[1].room)))) {
                s16 rotY = DEG_TO_BINANG((transitionActorList->rotY >> 7) & 0x1FF);
                s32 id = transitionActorList->id & 0x1FFF;
                s32 paramsMask = ((id == 5) || (id == 0x17)) ? 0x83FF : 0x3FF;

                if (Actor_SpawnAsChildAndCutscene(actorCtx, play, id, transitionActorList->pos.x,
                                                  transitionActorList->pos.y, transitionActorList->pos.z, 0, rotY, 0,
                                                  (i << 10) + (transitionActorList->params & paramsMask),
                                                  transitionActorList->rotY & 0x7F, 0x3FF, NULL, 1) != NULL) {
                    transitionActorList->id = -transitionActorList->id;
                }
            }
        }
    }
}
#endif
}
