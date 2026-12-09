/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c:
 * EnTrt_ContinueShopping, which MM3D has call EnTrt_SetupStartShopping out of line; z_en_trt.cpp, where MM3D inlines
 * it into EnTrt_StartRedPotionConversation, has it static, so it is declared here. Bodies as mm's but for `this`,
 * which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnTrt_TestEndInteraction and EnTrt_ResetItemPosition are static (MM3D inlines them); TestEndInteraction reads B
 *   in the game state's input with CHECK_BTN_ANY where mm has CHECK_BTN_ALL (the same test for one button), as in
 *   En_Ossan.
 * - EnTrt_ContinueShopping does not set the A button's action (mm's Interface_SetAButtonDoAction(play,
 *   DO_ACTION_DECIDE)) and reads the answer with Message_GetChoiceIndex() (mm's play->msgCtx.choiceIndex).
 */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_SetupStartShopping(PlayState* play, EnTrt* self, u8 skipHello); // 0x2F1950

static s32 EnTrt_TestEndInteraction(EnTrt* self, PlayState* play, Input* input) {
    if (CHECK_BTN_ANY(input->buttonsPressed, PAD_B)) {
        EnTrt_EndInteraction(play, self);
        return true;
    }
    return false;
}

static void EnTrt_ResetItemPosition(EnTrt* self) {
    self->shopItemSelectedTween = 0.0f;
    EnTrt_PositionSelectedItem(self);
}

void EnTrt_ContinueShopping(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    Player* player = GET_PLAYER(play);
    EnGirlA* item;

    if (talkState == TEXT_STATE_CHOICE) {
        if (Message_ShouldAdvance(play)) {
            EnTrt_ResetItemPosition(self);
            item = self->items[self->cursorIndex];
            item->restockFunc(play, item);
            if (!EnTrt_TestEndInteraction(self, play, CONTROLLER1(&play->state))) {
                switch (Message_GetChoiceIndex()) {
                    case 0:
                        Audio_PlaySfx_MessageDecide();
                        player->actor.shape.rot.y = BINANG_ROT180(player->actor.shape.rot.y);
                        player->stateFlags2 |= PLAYER_STATE2_20000000;
                        Message_StartTextbox(play, self->textId, &self->actor);
                        EnTrt_SetupStartShopping(play, self, true);
                        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
                        break;

                    case 1:
                    default:
                        Audio_PlaySfx_MessageCancel();
                        EnTrt_EndInteraction(play, self);
                        break;
                }
            }
        }
    } else if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            EnTrt_ResetItemPosition(self);
            item = self->items[self->cursorIndex];
            item->restockFunc(play, item);
            EnTrt_EndInteraction(play, self);
        }
    }
}
}
