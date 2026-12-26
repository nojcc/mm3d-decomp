/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * func_80ADF7CC in its own unit: z_en_takaraya.cpp's matched function inlines func_80ADF4E0.
 * The skeleton update is FUN_004cfab0 and the talk animation is FUN_00515538 of index 12 (mm's
 * object_bg_Anim_00AD98), morphing by 5. On text 0x77A with the kickout time passed it queues bombers
 * notebook event 24, closes the box, clears both kickout flags at once, and plays that animation only
 * when the current one is index 9. SetupWait and SetupTalk are the stores of EnTakaraya_Wait and
 * EnTakaraya_Talk. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

extern u16 D_80ADFB50[];

#ifdef NON_MATCHING
// 17 off, two words short (72 vs 74). The current animation is one ldr at this+0x234; the game adds the
// skeleton base and loads +0x3C, and has a nop between that compare and the branch.
void func_80ADF7CC(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->actor.textId == 0x77A) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
                Message_BombersNotebookQueueEvent(play, 24, -1);
                Message_CloseTextbox(play);
                CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x03));
                if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)9) {
                    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, 5.0f);
                }
                self->actionFunc = EnTakaraya_Wait;
            } else {
                self->actor.textId = 0x77C;
                Message_ContinueTextbox(play, self->actor.textId);
            }
        } else {
            self->actor.textId = D_80ADFB50[GET_PLAYER_FORM];
            Message_ContinueTextbox(play, self->actor.textId);
            FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, 5.0f);
            self->actionFunc = EnTakaraya_Talk;
        }
    }
}
#endif
}
