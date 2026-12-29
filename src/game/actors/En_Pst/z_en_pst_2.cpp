/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pst/z_en_pst.c.
 * EnPst_OverrideLimbDraw is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Pst/z_en_pst.h"

extern "C" {

#ifdef NON_MATCHING
// mm only moves the mail slot's limb. MM3D's: the slot's flap opens and shuts while the postbox talks, as mm's En_Tab
// moves a mouth (func_80BE0A98), with the step scaled by 2/3. About 15 words off: the registers (from 0x53604C).
s32 EnPst_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnPst* self = (EnPst*)thisx;

    if (limbIndex == 9) {
        Player* player = GET_PLAYER(play);
        s32 msgState = Message_GetState(&play->msgCtx);

        self->unk_A74 += ((self->unk_A70 != 0.0f) ? 40.0f : -40.0f) * 2.0f / 3.0f;
        self->unk_A74 = CLAMP(self->unk_A74, 0.0f, 80.0f);

        if ((player->talkActor == &self->actor) &&
            ((Message_GetCurrentTextId() < 0xFF) || (Message_GetCurrentTextId() > 0x200)) &&
            (msgState == TEXT_STATE_FADING) && (self->unk_AA0 == TEXT_STATE_FADING)) {
            if ((play->frames % 3) == 0) {
                self->unk_A70 = (self->unk_A70 == 0.0f) ? 1.0f : 0.0f;
            }
        } else {
            self->unk_A70 = 0.0f;
        }
        self->unk_AA0 = msgState;
    }
    return false;
}
#endif
}
