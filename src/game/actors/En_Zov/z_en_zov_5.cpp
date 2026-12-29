/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * func_80BD1DB8 is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Zov/z_en_zov.h"
#include "z3Daudio.h"
#include "sound/seq_player_mgr.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: unk_C535 is cleared, and the message and the music are stopped through their managers. 11 words off: the
// registers of the exit's fields (0x282D10 to 0x282D38).
void func_80BD1DB8(EnZov* self, PlayState* play) {
    func_80BD1764(self);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x1033:
            case 0x1034:
            case 0x1035:
            case 0x1036:
            case 0x1037:
            case 0x1038:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x1039:
                play->nextEntrance = play->setupExitList[ENZOV_GET_FE00(&self->actor)];
                play->transitionType = TRANS_TYPE_FADE_WHITE_FAST;
                play->unk_C535 = 0;
                play->transitionTrigger = TRANS_TRIGGER_START;
                SET_WEEKEVENTREG(WEEKEVENTREG_78_01);
                self->actionFunc = func_80BD1D94;
                FUN_00606b1c(MessageMgr_Get()->window, 1);
                SeqPlayerMgr::Get().StopSequence(0, 30, 1);
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80BD1F1C;
                break;
        }
    }
}
#endif
}
