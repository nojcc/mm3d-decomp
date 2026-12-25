/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c. EnBigpo_UpdateFire, in its own unit. `this` is `self`. */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

void EnBigpo_UpdateFire(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnBigpo* self = (EnBigpo*)thisx;

    self->actor.shape.rot.y = BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)));
    self->actionFunc(self, play2);
}
}
