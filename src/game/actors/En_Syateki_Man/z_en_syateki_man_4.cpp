/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Swamp_EndGame. `this` is `self`. MM3D's: the wait to talk is 23 (0x4153A4; mm 15), the last test is 8
 * and -14 (0x4154BC, 0x4154C8; mm 5 and -10), and after a low score notebook event 0x119 or 0x11A is queued unless two
 * bits of the save are set, then event 0x15 (0x415454 to 0x4154AC). The score is shifted into the save as it is
 * (0x415394), where mm casts it to u16. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_Swamp_EndGame(EnSyatekiMan* self, PlayState* play) {
    if ((self->shootingGameState == SG_GAME_STATE_RUNNING) || (self->shootingGameState == SG_GAME_STATE_GIVING_BONUS)) {
        self->octorokFlags = 0;
        self->dekuScrubFlags = 0;
        self->guayFlags = 0;
        self->wolfosFlags = 0;
        if (self->talkWaitTimer <= 0) {
            if (HS_GET_SWAMP_SHOOTING_GALLERY_HIGH_SCORE() < self->score) {
                HS_SET_SWAMP_SHOOTING_GALLERY_HIGH_SCORE(self->score);
            }

            self->talkWaitTimer = 23;
            if (self->score >= SG_SWAMP_PERFECT_SCORE_WITHOUT_BONUS) {
                Message_StartTextbox(play, 0xA34, &self->actor);
                self->prevTextId = 0xA34;
                self->shootingGameState = SG_GAME_STATE_ENDED;
            } else if (self->score >= 2000) {
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED);
                    self->shootingGameState = SG_GAME_STATE_NONE;
                    gCommonData.minigameStatus = 3;
                    self->actionFunc = EnSyatekiMan_Swamp_Idle;
                    return;
                }

                Message_StartTextbox(play, 0xA35, &self->actor);
                self->prevTextId = 0xA35;
                self->shootingGameState = SG_GAME_STATE_ONE_MORE_GAME;
                self->score = 0;
            } else {
                Message_StartTextbox(play, 0xA32, &self->actor);
                self->prevTextId = 0xA32;
                self->shootingGameState = SG_GAME_STATE_ENDED;
                if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(106, 0x40))) {
                    Message_BombersNotebookQueueEvent(play, 0x119, self->prevTextId);
                } else if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(107, 0x01))) {
                    Message_BombersNotebookQueueEvent(play, 0x11A, self->prevTextId);
                }
                Message_BombersNotebookQueueEvent(play, 0x15, self->prevTextId);
            }

            self->actionFunc = EnSyatekiMan_Swamp_Talk;
        } else {
            self->talkWaitTimer--;
        }
    }

    if (self->talkWaitTimer < 8) {
        play->bButtonAmmoPlusOne = -14;
    }
}
}
