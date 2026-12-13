/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80BFF9B0, in its own unit so the one-caller statics in the other units stay inlined.
 * `this` is `self`.
 * MM3D's: D_80C009F0 is a field of play, the talk animation is index 3, and the text ids come from
 * D_80C00A54 and D_80C00A70. */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void func_80BFF9B0(EnBomjima* self, PlayState* play) {
    if (play->D_80C009F0 >= 4) {
        Player* player = GET_PLAYER(play);

        play->D_80C009F0 = 0;
        self->unk_2C8 = 9;
        if (player->transformation == PLAYER_FORM_DEKU) {
            SET_WEEKEVENTREG(WEEKEVENTREG_73_10);
            SET_WEEKEVENTREG(WEEKEVENTREG_77_02);
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_85_02);
            SET_WEEKEVENTREG(WEEKEVENTREG_85_01);
        }

        CLEAR_WEEKEVENTREG(WEEKEVENTREG_11_01);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_11_02);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_11_04);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_11_08);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_11_10);

        CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_01);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_02);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_04);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_08);
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_76_10);

        gCommonData.save.bombersCaughtNum = 0;
        gCommonData.save.bombersCaughtOrder[0] = 0;
        gCommonData.save.bombersCaughtOrder[1] = 0;
        gCommonData.save.bombersCaughtOrder[2] = 0;
        gCommonData.save.bombersCaughtOrder[3] = 0;
        gCommonData.save.bombersCaughtOrder[4] = 0;

        EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
        self->unk_2C8 = 9;

        if (player->transformation == PLAYER_FORM_DEKU) {
            self->actor.textId = D_80C00A54[self->unk_2C8];
        } else {
            self->actor.textId = D_80C00A70[self->unk_2C8];
        }
        Message_ContinueTextbox(play, self->actor.textId);
        self->actionFunc = func_80BFFB40;
    }
}
}
