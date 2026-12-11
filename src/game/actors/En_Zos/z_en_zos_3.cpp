/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * func_80BBBCBC in its own unit so it does not reschedule the matched functions in z_en_zos.cpp.
 * ChangeAnim takes MM3D's skip and morph arguments; the morph here is -5.0f. */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void func_80BBB574(EnZos* self, PlayState* play); // 0x2AAC08

void func_80BBBCBC(EnZos* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_ARMS_OUT, ANIMMODE_LOOP, true, -5.0f);
        Message_StartTextbox(play, 0x124D, &self->actor);
        self->actionFunc = func_80BBB574;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}
}
