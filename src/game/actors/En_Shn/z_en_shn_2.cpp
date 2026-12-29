/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Shn/z_en_shn.c.
 * EnShn_OverrideLimbDraw (FUN_00535ca0) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Shn/z_en_shn.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the head is limb 8 (mm's BURLY_GUY_LIMB_HEAD is 15) and keeps its display list, and the limb's own matrix is
// moved. About 24 words off: the game picks unk_2D0's value and stores it once (0x535DAC). It matches with ?: in place
// of mm's if and else, which has no reason but the generated code (CONTRIBUTING section 6).
static void func_80AE6488(EnShn* self, PlayState* play, MtxF* mtx) {
    Player* player = GET_PLAYER(play);
    s32 talkState = Message_GetState(&play->msgCtx);

    self->unk_2D4 += (self->unk_2D0 != 0.0f) ? 40.0f : -40.0f;
    self->unk_2D4 = CLAMP(self->unk_2D4, 0.0f, 80.0f);
    Mtx_Translate(mtx, self->unk_2D4, 0.0f, 0.0f);
    if ((&self->actor == player->talkActor) &&
        ((Message_GetCurrentTextId() < 0xFF) || (Message_GetCurrentTextId() >= 0x201)) &&
        (talkState == TEXT_STATE_FADING) && (self->prevTalkState == TEXT_STATE_FADING)) {
        if (play->frames % 2 == 0) {
            if (self->unk_2D0 != 0.0f) {
                self->unk_2D0 = 0.0f;
            } else {
                self->unk_2D0 = 1.0f;
            }
        }
    } else {
        self->unk_2D0 = 0.0f;
    }
    self->prevTalkState = talkState;
}

s32 FUN_00535ca0(PlayState* play, s32 limbIndex, MtxF* mtx, struct Unk3A6A1C* thisx) {
    EnShn* self = (EnShn*)thisx;

    if (limbIndex == 8) {
        func_80AE6488(self, play, mtx);
    }
    return false;
}
#endif
}
