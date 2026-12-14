/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tanron6/z_en_tanron6.c.
 * EnTanron6_Update, in its own unit so the matched functions in z_en_tanron6.cpp stay as they are.
 * `this` is `self`. The background check is 10, 40 and 40. */
#include "game/actors/En_Tanron6/z_en_tanron6.h"

extern "C" {

void EnTanron6_Update(Actor* thisx, PlayState* play) {
    EnTanron6* self = (EnTanron6*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 10.0f, 40.0f, 40.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                UPDBGCHECKINFO_FLAG_10);
}
}
