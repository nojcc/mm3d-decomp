/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hakaisi/z_obj_hakaisi.c.
 * func_80B14460. `this` is `self`. The two setups are the action stores. The facing test is mm's
 * `ABS_ALT < 0x2000`. unk_248 is mm's unk_198. */
#include "game/actors/Obj_Hakaisi/z_obj_hakaisi.h"

extern "C" {

void func_80B14460(ObjHakaisi* self, PlayState* play) {
    s16 angle = BINANG_SUB(self->dyna.actor.shape.rot.y, self->dyna.actor.yawTowardsPlayer);

    if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
        self->actionFunc = func_80B14524;
    } else if (self->dyna.actor.textId != 0) {
        if (ABS_ALT(angle) < 0x2000) {
            Actor_OfferTalk(&self->dyna.actor, play, 100.0f);
        }
    }

    if (self->unk_248 == 1) {
        self->actionFunc = func_80B1456C;
    }
}
}
