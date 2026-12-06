/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"

extern "C" {

void EnMttag_ShowCantWinMessage(EnMttag* self, PlayState* play) {
    Message_StartTextbox(play, 0xE97, NULL); // You can't win now...
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
    self->actionFunc = EnMttag_HandleCantWinChoice;
}

void EnMttag_WaitForIntroCutsceneToEnd(EnMttag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() != self->actor.csId) {
        SET_WEEKEVENTREG(WEEKEVENTREG_12_02);
        self->actionFunc = EnMttag_RaceStart;
    }
}
}
