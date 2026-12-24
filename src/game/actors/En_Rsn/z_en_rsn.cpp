/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rsn/z_en_rsn.c: EnRsn_Update, the update slot of the actor's profile
 * (0x68289C). `this` is `self`. MM3D's updates the skeleton with FUN_004cfab0 and leaves out mm's Actor_TrackPlayer. */
#include "game/actors/En_Rsn/z_en_rsn.h"

extern "C" {

void EnRsn_Update(Actor* thisx, PlayState* play) {
    EnRsn* self = (EnRsn*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    FUN_004cfab0(&self->skelAnime);
}
}
