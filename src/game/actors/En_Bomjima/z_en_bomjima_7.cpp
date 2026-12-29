/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80BFF52C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

#ifdef NON_MATCHING
// About 12 words off: the game reaches the second table from the first (0x4C40D4).
static void func_80BFE65C(EnBomjima* self) {
    self->unk_2BC = 0;
    self->unk_2C0 = 0;
    self->unk_2BE = 0;
    self->unk_2A2 = 0;
    self->unk_290 = 0;
    self->unk_29A = 0;
}

void func_80BFF52C(EnBomjima* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if (Message_GetChoiceIndex() == 0) {
            Player* player = GET_PLAYER(play);

            Audio_PlaySfx_MessageDecide();
            func_80BFE65C(self);
            self->unk_28E = 0;
            self->unk_29A = 0;
            self->unk_2C8 = 8;
            if (player->transformation == PLAYER_FORM_DEKU) {
                self->actor.textId = D_80C00A54[self->unk_2C8];
            } else {
                self->actor.textId = D_80C00A70[self->unk_2C8];
            }
            Message_ContinueTextbox(play, self->actor.textId);
            Audio_PlaySfx(NA_SE_SY_FOUND);
            EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_JUMP, 1.0f);
            self->action = 5;
            self->actionFunc = func_80BFF6CC;
        } else {
            Player* player = GET_PLAYER(play);

            Audio_PlaySfx_MessageCancel();
            func_80BFE65C(self);
            self->unk_2C8 = 10;
            if (player->transformation == PLAYER_FORM_DEKU) {
                self->actor.textId = D_80C00A54[self->unk_2C8];
                self->unk_2E8 = 1;
            } else {
                self->actor.textId = D_80C00A70[self->unk_2C8];
                self->unk_2EA = 1;
            }
            Message_ContinueTextbox(play, self->actor.textId);
            func_80C00234(self);
        }
    }
}
#endif
}
