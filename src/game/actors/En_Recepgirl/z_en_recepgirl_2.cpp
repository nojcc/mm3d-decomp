/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Recepgirl/z_en_recepgirl.c:
 * EnRecepgirl_Talk, which calls EnRecepgirl_SetupWait (z_en_recepgirl.cpp) out of line, where armcc would inline it
 * in one unit. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the animation
 * is read with FUN_00610858 (mm reads skelAnime.animation) and played by index, SkelAnime_Update being FUN_004cfab0;
 * where mm loops object_bg_Anim_001384 MM3D calls FUN_00512ba4 (Animation_PlayLoop by index), and where mm morphs
 * into object_bg_Anim_000968 or loops object_bg_Anim_009890 over 10 frames after object_bg_Anim_00AD98, MM3D plays
 * them at once with FUN_0050f550 (Animation_PlayOnce by index) and FUN_00512ba4; FUN_00515538 is mm's
 * Animation_MorphToPlayOnce.
 */
#include "game/actors/En_Recepgirl/z_en_recepgirl.h"

extern "C" {

void EnRecepgirl_Talk(EnRecepgirl* self, PlayState* play) {
    u8 talkState;

    if (FUN_004cfab0(&self->skelAnime)) {
        if (FUN_00610858(&self->skelAnime) == ENRECEPGIRL_ANIM_00A280) {
            FUN_00512ba4(&self->skelAnime, 2); // ENRECEPGIRL_ANIM_001384
        } else if (FUN_00610858(&self->skelAnime) == ENRECEPGIRL_ANIM_00AD98) {
            if (self->actor.textId == 0x2ADA) { // Mayor's office is on the left (meeting ongoing)
                FUN_0050f550(&self->skelAnime, ENRECEPGIRL_ANIM_000968);
            } else {
                FUN_00512ba4(&self->skelAnime, 3); // ENRECEPGIRL_ANIM_009890
            }
        } else {
            if (self->actor.textId == 0x2ADA) { // Mayor's office is on the left (meeting ongoing)
                Animation_MorphToLoop(&self->skelAnime, ENRECEPGIRL_ANIM_009890, 10.0f);
            } else {
                FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00A280, -4.0f);
            }
        }
    }

    talkState = Message_GetState(&play->msgCtx);
    if (talkState == TEXT_STATE_CLOSING) {
        self->actor.textId = 0x2ADC; // hear directions again?
        EnRecepgirl_SetupWait(self);
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->actor.textId == 0x2AD9) {
            Flags_SetSwitch(play, ENRECEPGIRL_GET_SWITCH_FLAG(&self->actor));
            FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00AD98, 10.0f);

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RESOLVED_MAYOR_MEETING)) {
                self->actor.textId = 0x2ADF; // Mayor's office is on the left (meeting ended)
            } else {
                self->actor.textId = 0x2ADA; // Mayor's office is on the left (meeting ongoing)
            }
        } else if (self->actor.textId == 0x2ADC) { // hear directions again?
            FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_00AD98, 10.0f);
            self->actor.textId = 0x2ADD;
        } else {
            FUN_00515538(&self->skelAnime, ENRECEPGIRL_ANIM_000968, 10.0f);

            if (self->actor.textId == 0x2ADD) {
                self->actor.textId = 0x2ADE;           // Mayor's office is on the left, drawing room on the right
            } else if (self->actor.textId == 0x2ADA) { // Mayor's office is on the left (meeting ongoing)
                self->actor.textId = 0x2ADB;           // drawing room on the right
            } else {
                self->actor.textId = 0x2AE0; // drawing room on the right, don't go in without an appointment
            }
        }
        Message_ContinueTextbox(play, self->actor.textId);
    }
}
}
