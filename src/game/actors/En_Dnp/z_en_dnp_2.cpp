/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dnp/z_en_dnp.c. func_80B3D3F8.
 * `this` is `self`.
 * MM3D's: the offer mask is 7. mm's script is named sMsgScript; that name is the bjt script here, so this one is
 * sDnpMsgScript. */
#include "game/actors/En_Dnp/z_en_dnp.h"

extern "C" {

extern MsgScript sDnpMsgScript[];
void func_80B3D2D4(EnDnp* self, PlayState* play);

void func_80B3D3F8(EnDnp* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, sDnpMsgScript, NULL, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_F0C, SUBS_OFFER_MODE_ONSCREEN, 7);
        self->unk_F0C &= ~8;
        self->actionFunc = func_80B3D2D4;
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x2AA8);
    }
}
}
