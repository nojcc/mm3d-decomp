/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * func_80BA0AD8 (FUN_00282df4) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

#ifdef NON_MATCHING
// func_80BA08E8 is inlined. 15 words off: the registers of the rotation (0x282E2C) and of the player's form (0x282E68).
static void func_80BA08E8(EnZob* self, PlayState* play) {
    s32 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x01))) {
            textId = 0x1257;
            self->unk_304 = 3;
            EnZob_ChangeAnim(self, ENZOB_ANIM_4, ANIMMODE_ONCE, -5.0f);
        } else if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(78, 0x40))) {
            textId = 0x1256;
            self->unk_304 = 1;
            EnZob_ChangeAnim(self, ENZOB_ANIM_2, ANIMMODE_ONCE, -5.0f);
        } else {
            textId = 0x1255;
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(78, 0x40));
            self->unk_304 = 1;
            EnZob_ChangeAnim(self, ENZOB_ANIM_2, ANIMMODE_ONCE, -5.0f);
        }
    } else {
        textId = 0x1254;
        self->unk_304 = 3;
        EnZob_ChangeAnim(self, ENZOB_ANIM_5, ANIMMODE_ONCE, -5.0f);
    }

    Message_StartTextbox(play, textId, &self->actor);
}

void FUN_00282df4(EnZob* self, PlayState* play) {
    func_80B9F86C(self);

    if (self->actor.home.rot.y != self->actor.shape.rot.y) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 2, 0x1000, 0x200);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_00282a34;
        func_80BA08E8(self, play);
    } else if ((self->actor.xzDistToPlayer < 120.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
               Actor_IsFacingPlayer(&self->actor, 0x3000)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif
}
