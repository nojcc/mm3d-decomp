/* armcc 5.04 b82 matched TU. */
/* FUN_004ae710 (0x4AE710): queues its cutscene, stops, and starts FUN_003e6c58 after the current action. Written from
 * the game's code. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void FUN_004ae710(EnBigslime* self) {
    if (CutsceneManager_GetCurrentCsId() == 0x7D) {
        CutsceneManager_Stop(0x7D);
    }
    if (self->actor.colChkInfo.health == 0) {
        self->csId = self->actor.csId;
    }
    CutsceneManager_Queue(self->csId, 1);
    self->actionFuncStored = self->actionFunc;
    self->actor.speed = 0.0f;
    self->actionFunc = FUN_003e6c58;
}
}
