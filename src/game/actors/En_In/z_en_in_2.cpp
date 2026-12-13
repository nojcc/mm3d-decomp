/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_In/z_en_in.c.
 * func_808F4270. MM3D's: the chosen answer is Message_GetChoiceIndex (the window, not the msgCtx
 * argument), rupees are gCommonData.save.rupees, and func_808F4108 is inlined. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void Actor_ContinueText(PlayState* play, Actor* actor, u16 textId); // 0x2A3204, defined in code_800E8EA0.cpp

static void func_808F4108(EnIn* self, PlayState* play, u16 textId) {
    Actor_ChangeFocus(&self->actor, play, &self->unk4A4->actor);
    self->actor.textId = 0;
    self->unk4A4->actor.textId = textId;
    self->unk4A4->unkF54 = 2;
    self->unkF54 = 0;
}

#ifdef NON_MATCHING
// 21 off, one word short (66 vs 67). The price test lacks the game's cmnne against -1, and the fee
// is held in r9 where the game uses r7.
s32 func_808F4270(PlayState* play, EnIn* self, s32 arg2, MessageContext* msgCtx, s32 arg4) {
    s32 fee = (play->msgCtx.firstChoicePrice != 0xFFFF) ? play->msgCtx.firstChoicePrice : 10;

    if (Message_GetChoiceIndex() == 0) {
        Audio_PlaySfx_MessageDecide();
        if (gCommonData.save.rupees >= fee) {
            Rupees_ChangeBy(-fee);
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_57_01)) {
                if (arg4) {
                    Actor_ContinueText(play, &self->actor, 0x3474);
                } else {
                    func_808F4108(self, play, 0x3474);
                }
            } else {
                if (arg4) {
                    Actor_ContinueText(play, &self->actor, 0x3475);
                } else {
                    func_808F4108(self, play, 0x3475);
                }
            }
        } else {
            Audio_PlaySfx(NA_SE_SY_ERROR);
            if (arg4) {
                Actor_ContinueText(play, &self->actor, 0x3473);
            } else {
                func_808F4108(self, play, 0x3473);
            }
        }
    } else {
        Audio_PlaySfx_MessageCancel();
        Actor_ContinueText(play, &self->actor, 0x3472);
    }
    return 0;
}
#endif
}
