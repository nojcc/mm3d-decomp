/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.c.
 * BgDblueMovebg_Update, in its own unit so the matched functions stay as they are. `this` is `self`.
 * The update also clears unk_468. */
#include "game/actors/Bg_Dblue_Movebg/z_bg_dblue_movebg.h"

extern "C" {

void BgDblueMovebg_Update(Actor* thisx, PlayState* play) {
    BgDblueMovebg* self = (BgDblueMovebg*)thisx;

    self->actionFunc(self, play);

    if (self->unk_172 & 8) {
        if (SubS_StartCutscene(&self->dyna.actor, self->csId, CS_ID_NONE, SUBS_CUTSCENE_WITH_PLAYER)) {
            self->unk_172 &= ~8;
        }
    }
    self->unk_468 = 0;
}
}
