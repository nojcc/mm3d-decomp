/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * func_80ADF7CC in its own unit: z_en_takaraya.cpp's matched function inlines func_80ADF4E0. `this` is `self`.
 * MM3D inlines EnTakaraya_SetupWait (static here) and EnTakaraya_SetupTalk (in the header). MM3D's: the skeleton update
 * is FUN_004cfab0; on text 0x77A with the kickout time passed it first queues bombers' notebook event 24 (0x3BCEA8);
 * the animations are indices, 9 for mm's object_bg_Anim_001384 and 12 for object_bg_Anim_00AD98; MorphToPlayOnce is
 * FUN_00515538; and the current animation is read with the getter FUN_00610858 (0x3BCEC4). */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

static void EnTakaraya_SetupWait(EnTakaraya* self) {
    if (FUN_00610858(&self->skelAnime) == (struct AnimationHeader*)9) {
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, 5.0f);
    }
    self->actionFunc = EnTakaraya_Wait;
}

void func_80ADF7CC(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->actor.textId == 0x77A) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
                Message_BombersNotebookQueueEvent(play, 24, -1);
                Message_CloseTextbox(play);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED);
                EnTakaraya_SetupWait(self);
            } else {
                self->actor.textId = 0x77C;
                Message_ContinueTextbox(play, self->actor.textId);
            }
        } else {
            self->actor.textId = D_80ADFB50[GET_PLAYER_FORM];
            Message_ContinueTextbox(play, self->actor.textId);
            FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, 5.0f);
            EnTakaraya_SetupTalk(self);
        }
    }
}
}
