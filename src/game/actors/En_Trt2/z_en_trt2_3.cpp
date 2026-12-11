/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * func_80AD4550 in its own unit so it does not reschedule the matched functions in z_en_trt2.cpp.
 * Closing the text is FUN_001d17fc(MessageMgr_Get()->window, 1), where mm sets msgMode and stateTimer. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

#ifdef NON_MATCHING
// Same size, 20 off. Message_GetState is sunk below the form check; the game calls it first and keeps the result.
void func_80AD4550(EnTrt2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->transformation != PLAYER_FORM_HUMAN) && (player->transformation != PLAYER_FORM_FIERCE_DEITY)) {
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_FLY_LOOK_AROUND);
        self->unk_FF2 = 17;
    }
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
    }
}
#endif
}
