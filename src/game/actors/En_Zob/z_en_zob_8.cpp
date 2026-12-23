/* armcc 5.04 b82 matched TU. */
/* FUN_00575780 (0x575780): speaks up once its cutscene plays. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void FUN_00575780(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
        self->actor.flags &= ~0x10000;
        Message_StartTextbox(play, 0x120D, &self->actor);
        self->unk_304 = 3;
        EnZob_ChangeAnim(self, 5, 2, -5.0f);
        self->actionFunc = func_80BA00BC;
        Player_SetCsActionWithHaltedActors(play, &self->actor, 7);
        self->unk_B8C = true;
    }
}
}
