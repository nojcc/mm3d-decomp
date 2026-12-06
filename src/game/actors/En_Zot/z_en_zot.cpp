/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zot/z_en_zot.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B975F8(EnZot* self, PlayState* play) {
    func_80B96D4C(self);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B973BC;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 10000.0f, 1000.0f, PLAYER_IA_NONE);
    }
}

void func_80B98F30(EnZot* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = func_80B990A4;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_BLUE, 10000.0f, 50.0f);
    }
}

void func_80B979DC(EnZot* self, PlayState* play) {
    if (func_80B96E5C(self)) {
        self->actionFunc = func_80B97B5C;
        EnZot_ChangeAnim(self, ENZOT_ANIM_0, ANIMMODE_LOOP);
        self->actor.speed = 0.0f;
    } else {
        self->actor.speed = 1.5f;
    }
}

void func_80B97E0C(EnZot* self, PlayState* play) {
    if (self->unk_D84 & 0x40) {
        self->actionFunc = func_80B97D6C;
        EnZot_ChangeAnim(self, ENZOT_ANIM_3, ANIMMODE_LOOP);
    }
}
}
