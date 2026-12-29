/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_Town_EndGame. `this` is `self`; Flags_SetAllTreasure is FUN_005001fc. MM3D's:
 * - the wait counts down first, and at 0 a score of 50 plays the fanfare and shows the letters (0x4133A8 to 0x4133F8);
 * the wait is then -1, which the end tests for (0x4133BC), where mm counts down in an else;
 * - the wait to talk is 23 (0x413418; mm 15), and the last test is 8 and -14 (0x4135A0, 0x4135AC; mm 5 and -10);
 * - the score is compared with the high score, not the other way round (0x41342C, 0x413488), and stored with a mask
 * (0x413508), where mm casts it to u16;
 * - with neither a new record nor a score of 50, notebook event 0x118 or 0x130 is queued unless two bits of the save
 * are set, then event 0x14 (0x41353C to 0x413590). */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_Town_EndGame(EnSyatekiMan* self, PlayState* play) {
    if (self->shootingGameState == SG_GAME_STATE_RUNNING) {
        self->octorokFlags = 0;
        if (self->talkWaitTimer > 0) {
            self->talkWaitTimer--;
        } else if (self->talkWaitTimer == 0) {
            if (self->score == 50) {
                Audio_PlayFanfare(0x1000022, 1);
                FUN_002d3304(play, 1);
            }
            self->talkWaitTimer = -1;
        }

        if ((self->talkWaitTimer <= -1) && !play->interfaceCtx.perfectLettersOn) {
            FUN_005001fc(play, self->score);
            self->talkWaitTimer = 23;
            if ((self->score > HS_GET_TOWN_SHOOTING_GALLERY_HIGH_SCORE()) || (self->score == 50)) {
                if (self->score > HS_GET_TOWN_SHOOTING_GALLERY_HIGH_SCORE()) {
                    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_QUIVER_UPGRADE)) {
                        Message_StartTextbox(play, 0x407, &self->actor);
                        self->prevTextId = 0x407;
                    } else if (self->score == 50) {
                        Message_StartTextbox(play, 0x405, &self->actor);
                        self->prevTextId = 0x405;
                    } else {
                        Message_StartTextbox(play, 0x407, &self->actor);
                        self->prevTextId = 0x407;
                    }
                } else if (self->score == 50) {
                    Message_StartTextbox(play, 0x406, &self->actor);
                    self->prevTextId = 0x406;
                }

                HS_SET_TOWN_SHOOTING_GALLERY_HIGH_SCORE(self->score);
                self->shootingGameState = SG_GAME_STATE_ENDED;
            } else {
                if (CURRENT_DAY != 3) {
                    Message_StartTextbox(play, 0x401, &self->actor);
                    self->prevTextId = 0x401;
                } else {
                    Message_StartTextbox(play, 0x403, &self->actor);
                    self->prevTextId = 0x403;
                }

                self->shootingGameState = SG_GAME_STATE_ONE_MORE_GAME;

                if (!(gCommonData.save.unk_12B2 & 0x10)) {
                    Message_BombersNotebookQueueEvent(play, 0x118, self->prevTextId);
                } else if (!(gCommonData.save.unk_12CA & 2)) {
                    Message_BombersNotebookQueueEvent(play, 0x130, self->prevTextId);
                }
                Message_BombersNotebookQueueEvent(play, 0x14, self->prevTextId);
            }

            self->actionFunc = FUN_002f5b90;
        }
    }

    if (self->talkWaitTimer < 8) {
        play->bButtonAmmoPlusOne = -14;
    }
}
}
