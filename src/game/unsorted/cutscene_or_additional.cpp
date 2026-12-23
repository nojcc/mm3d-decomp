/* armcc 5.04 b82 matched TU. */
/* FUN_0052b980 (0x52B980): plays its cutscene, or the one after it once it has played, and marks it played. Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_0052b980(Actor* actor, PlayState* play) {
    s16 csId = actor->csId;

    if (gCommonData.save.unk_12D2 & 0x20) {
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }
    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, actor);
        gCommonData.save.unk_12D2 |= 0x20;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}
}
