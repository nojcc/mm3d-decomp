/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Recepgirl/z_en_recepgirl.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the
 * animation is read with FUN_00610858 (mm reads skelAnime.animation) and changed by index with FUN_00515538 (mm's
 * Animation_MorphToPlayOnce). EnRecepgirl_Wait faces the player within 0x3200 (mm 0x2000) and offers talk at 90
 * (mm 60). EnRecepgirl_Talk, which calls EnRecepgirl_SetupWait out of line, is in z_en_recepgirl_2.cpp. */
#include "game/actors/En_Recepgirl/z_en_recepgirl.h"

extern "C" {

void EnRecepgirl_SetupWait(EnRecepgirl* self) {
    if (FUN_00610858(&self->skelAnime) == ENRECEPGIRL_ANIM_001384) {
        FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00AD98, 5.0f);
    }
    self->actionFunc = EnRecepgirl_Wait;
}

static void EnRecepgirl_SetupTalk(EnRecepgirl* self) {
    FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00A280, -4.0f);
    self->actionFunc = EnRecepgirl_Talk;
}

void EnRecepgirl_Wait(EnRecepgirl* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (FUN_00610858(&self->skelAnime) == ENRECEPGIRL_ANIM_00A280) {
            FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00AD98, 5.0f);
        } else {
            Animation_MorphToLoop(&self->skelAnime, ENRECEPGIRL_ANIM_009890, -4.0f);
        }
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnRecepgirl_SetupTalk(self);
    } else if (Actor_IsFacingPlayer(&self->actor, 0x3200)) {
        Actor_OfferTalk(&self->actor, play, 90.0f);
        if (Player_GetMask(play) == PLAYER_MASK_KAFEIS_MASK) {
            self->actor.textId = 0x2367;
        } else if (Flags_GetSwitch(play, ENRECEPGIRL_GET_SWITCH_FLAG(&self->actor))) {
            self->actor.textId = 0x2ADC; // hear directions again?
        } else {
            self->actor.textId = 0x2AD9;
        }
    }
}
}
