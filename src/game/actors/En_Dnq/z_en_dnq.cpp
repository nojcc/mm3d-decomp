/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dnq/z_en_dnq.c. func_80A52FB8.
 * `this` is `self`.
 * MM3D's: the offer mask is 7, and the script pointer is the actor's. */
#include "game/actors/En_Dnq/z_en_dnq.h"

extern "C" {

void func_80A52FB8(EnDnq* self, PlayState* play) {
    s16 yaw = self->actor.yawTowardsPlayer;

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, NULL, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_37C, SUBS_OFFER_MODE_ONSCREEN, 7);
        self->unk_386 = 0;
        self->actionFunc = func_80A52DC8;
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, yaw, 3, 0x2AA8);
    }
}
}
