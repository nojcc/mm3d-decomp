/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * EnTakaraya_Wait, in its own unit so it does not outline the statics in z_en_takaraya.cpp. `this` is `self`.
 * The skeleton update is FUN_004cfab0. The animations are indices: 11 is mm's object_bg_Anim_00A280, 12 is
 * object_bg_Anim_00AD98 and 10 is object_bg_Anim_009890. MorphToPlayOnce is FUN_00515538. SetupTalk is the one
 * store of EnTakaraya_Talk, and the default text ids are the u16 table D_80ADFB2C. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

extern u16 D_80ADFB2C[];

#ifdef NON_MATCHING
// 14 words off, one short. The animation is one ldr of this+0x234; the game adds the skeleton base and loads
// the field at +0x3C, and the branch offsets move with that instruction.
static void EnTakaraya_SetupTalk(EnTakaraya* self) {
    self->actionFunc = EnTakaraya_Talk;
}

void EnTakaraya_Wait(EnTakaraya* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)11) {
            FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, 5.0f);
        } else {
            Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)10, -4.0f);
        }
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (Text_GetFaceReaction(play, FACE_REACTION_SET_TREASURE_CHEST_SHOP_GAL) == 0) {
            FUN_00515538(&self->skelAnime, (struct AnimationHeader*)11, -4.0f);
        }
        EnTakaraya_SetupTalk(self);
    } else if (Actor_IsFacingPlayer(&self->actor, 0x2000)) {
        self->actor.textId = Text_GetFaceReaction(play, FACE_REACTION_SET_TREASURE_CHEST_SHOP_GAL);
        if (self->actor.textId == 0) {
            self->actor.textId = D_80ADFB2C[GET_PLAYER_FORM];
        }
        self->formSwitchFlag = GET_PLAYER_FORM + self->switchFlag;
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif
}
