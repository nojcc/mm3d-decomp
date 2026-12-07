/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and two of MM3D's: the message
 * window closes with FUN_001d17fc, and func_80AD46F8 (static: MM3D inlines it) stops the bobbing between its heights,
 * comparing as `pos.y > home.y + 60.0f` where mm writes `home.y + 60.0f < pos.y`. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD4110(EnTrt2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_FE8 = 0x84C;
        Message_ContinueTextbox(play, self->unk_FE8);
        self->unk_FF2 = 10;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void func_80AD40AC(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->unk_FF2 = 13;
    }
}
void func_80AD3EF0(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            if ((Inventory_HasEmptyBottle() && !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) ||
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
                self->unk_FF2 = 12;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS);
                self->unk_FE8 = 0x88E;
                Message_StartTextbox(play, self->unk_FE8, &self->actor);
                self->unk_FF2 = 10;
            }
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_FF2 = 12;
    }
}

static void func_80AD46F8(EnTrt2* self) {
    if (self->actor.world.pos.y > (self->actor.home.pos.y + 60.0f)) {
        self->actor.velocity.y = -0.2f;
    } else if (self->actor.world.pos.y <= (self->actor.home.pos.y + 50.0f)) {
        self->actor.velocity.y = 0.2f;
    } else {
        self->actor.velocity.y = 0.0f;
    }
}

void func_80AD3CEC(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    func_80AD46F8(self);
    if (self->unk_1018) {
        Message_StartTextbox(play, self->unk_FE8, &self->actor);
        self->unk_1018 = false;
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
}
}
