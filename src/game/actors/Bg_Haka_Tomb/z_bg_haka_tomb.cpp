/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Tomb/z_bg_haka_tomb.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d; BgHakaTomb_SetupDoNothing is static here because MM3D inlines it. */
#include "game/actors/Bg_Haka_Tomb/z_bg_haka_tomb.h"

extern "C" {

static void BgHakaTomb_SetupDoNothing(BgHakaTomb* self) {
    self->actionFunc = BgHakaTomb_DoNothing;
}

void func_80BD6768(BgHakaTomb* self, PlayState* play) {
    if (SubS_StartCutscene(&self->dyna.actor, self->csIdList[0], CS_ID_NONE, SUBS_CUTSCENE_WITH_PLAYER)) {
        BgHakaTomb_SetupDoNothing(self);
    }
}
}
