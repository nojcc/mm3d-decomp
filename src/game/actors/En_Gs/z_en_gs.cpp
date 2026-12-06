/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gs/z_en_gs.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Gs/z_en_gs.h"

extern "C" {

static void func_80998040(EnGs* self, PlayState* play) {
    Message_DisplayOcarinaStaff(play, OCARINA_ACTION_FREE_PLAY);
    self->actionFunc = func_8099807C;
}

void func_80997FF0(EnGs* self, PlayState* play) {
    if (SubS_StartCutscene(&self->actor, play->playerCsIds[PLAYER_CS_ID_ITEM_OCARINA], CS_ID_NONE,
                           SUBS_CUTSCENE_NORMAL)) {
        func_80998040(self, play);
    }
}
}
