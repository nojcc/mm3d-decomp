/* armcc 5.04 b82 matched TU. */
/* FUN_004e7804 (0x4E7804): the action func_80C06870 sets (0x4E5F78): it waits for its cutscene, starts it and goes on
 * to FUN_0046bedc. Written from the game's code. */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

void FUN_004e7804(ObjMoonStone* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = FUN_0046bedc;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
