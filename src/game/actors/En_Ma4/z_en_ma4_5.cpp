/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma4/z_en_ma4.c.
 * EnMa4_HorsebackGameEnd. `this` is `self`. Both arms of the first test do the same because mm's first arm also
 * presses A, which MM3D leaves out; the game still reads and tests stateFlags1 (0x45B7FC to 0x45B80C).
 * MM3D's: the counter is in PlayState and counts to 38 and 75 (0x45B810, 0x45B818), it isn't set back to 0, and
 * unk_C535 is cleared with each transition type (0x45B8B0, 0x45B8D8). */
#include "game/actors/En_Ma4/z_en_ma4.h"

extern "C" {

void EnMa4_HorsebackGameEnd(EnMa4* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->stateFlags1 & PLAYER_STATE1_100000) {
        play->isOverrideInputOn = true;
    } else {
        play->isOverrideInputOn = true;
    }

    if (play->sMa4FrameCounter == 38) {
        if (self->poppedBalloonCounter == 10) {
            Message_StartTextbox(play, 0x334F, &self->actor);
            self->textId = 0x334F;
        } else {
            Message_StartTextbox(play, 0x334B, &self->actor);
            self->textId = 0x334B;
        }
    } else if (play->sMa4FrameCounter == 75) {
        play->isOverrideInputOn = false;
        play->nextEntrance = 0x6410;
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;

        if (self->poppedBalloonCounter == 10) {
            play->transitionType = TRANS_TYPE_80;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        } else {
            play->transitionType = TRANS_TYPE_64;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
        }

        self->poppedBalloonCounter = 0;
    }

    play->sMa4FrameCounter++;
}
}
