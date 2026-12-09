/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu/z_en_fu.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_809638F8
 * also fades a third colour MM3D keeps after the ambient colour (PlayState.unk_87C6). func_809638F8, func_80963F88,
 * func_80963258 and func_80962EBC are static (MM3D inlines them). D_80964C24 is placed at its address
 * (symbols/data.csv).
 * func_80962F10 is static (MM3D inlines it). func_80963630 sets the platform's (actor.child) freezeTimer to 15 while
 * it waits to talk (mm's 10, x1.5), and once the talk starts MM3D adds
 * Message_BombersNotebookQueueEvent(play, 22, unk_552) at the end (mm queues no notebook event here).
 */
#include "game/actors/En_Fu/z_en_fu.h"

extern "C" {

static s32 D_80964C24 = 0;

static s32 func_809638F8(PlayState* play) {
    s32 ret = true;

    if (play->adjLight1Color[0] > 17) {
        play->adjLight1Color[0] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[0] = 0;
    }

    if (play->adjLight1Color[1] > 17) {
        play->adjLight1Color[1] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[1] = 0;
    }

    if (play->adjLight1Color[2] > 17) {
        play->adjLight1Color[2] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[2] = 0;
    }

    if (play->adjAmbientColor[0] > 17) {
        play->adjAmbientColor[0] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[0] = 0;
    }

    if (play->adjAmbientColor[1] > 17) {
        play->adjAmbientColor[1] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[1] = 0;
    }

    if (play->adjAmbientColor[2] > 17) {
        play->adjAmbientColor[2] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[2] = 0;
    }

    if (play->unk_87C6[0] > 17) {
        play->unk_87C6[0] -= 17;
        ret = false;
    } else {
        play->unk_87C6[0] = 0;
    }

    if (play->unk_87C6[1] > 17) {
        play->unk_87C6[1] -= 17;
        ret = false;
    } else {
        play->unk_87C6[1] = 0;
    }

    if (play->unk_87C6[2] > 17) {
        play->unk_87C6[2] -= 17;
        ret = false;
    } else {
        play->unk_87C6[2] = 0;
    }
    return ret;
}

static void func_80963F88(EnFu* self, PlayState* play) {
    if (self->unk_542 == 1) {
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
        play->unk_C533 = 0;
    } else if (self->unk_542 == 2) {
        play->unk_C532 = 0;
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
    }
}

static void func_80963258(EnFu* self) {
    self->actionFunc = func_8096326C;
}

static void func_80962EBC(EnFu* self, PlayState* play) {
    if (self->unk_542 != 0) {
        if (self->actor.csId != CS_ID_NONE) {
            Camera_ChangeActorCsCamIndex(play->cameraPtrs[CAM_ID_MAIN],
                                         CutsceneManager_GetCutsceneEntry(self->actor.csId)->csCamId);
        }
    }
}

void func_80963350(EnFu* self, PlayState* play) {
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((self->unk_54A == 0) &&
        (((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) ||
         ((Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) && (play->msgCtx.stateTimer == 1)))) {
        Message_CloseTextbox(play);
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((self->unk_54A == 3) && !play->perfectLettersOn) {
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((fuKaiten->rotationSpeed != 0) || (fuKaiten->bounceSpeed != 0) || (fuKaiten->bounceHeight > 0.0f) ||
        !func_809638F8(play)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 0, 10, 10, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 0, 10, 15, 5);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 0.0f, 0.1f, 1.0f, 1.0f);
        Math_SmoothStepToF(&fuKaiten->elevation, 0.0f, 0.1f, 1.0f, 1.0f);
        func_80962EBC(self, play);
    } else if (D_80964C24 == 1) {
        D_80964C24 = 0;
        fuKaiten->bounce = 0;
        func_80963F88(self, play);
        play->isOverrideInputOn = true;
        func_80963258(self);
    }
}

static void func_80962F10(EnFu* self) {
    self->unk_548 = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    SET_WEEKEVENTREG(WEEKEVENTREG_08_01);
    self->actionFunc = func_80962F4C;
}

void func_80962BCC(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((fuKaiten->rotationSpeed < 100) || (fuKaiten->bounceHeight < 30.0f) || (fuKaiten->bounceSpeed < 600)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 100, 10, 5, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 600, 20, 10, 10);
        Math_SmoothStepToF(&fuKaiten->elevation, 10.0f, 0.1f, 1.0f, 1.0f);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 30.0f, 0.1f, 1.0f, 1.0f);
        return;
    }

    Audio_PlaySfx(NA_SE_SY_FOUND);
    player->stateFlags1 &= ~PLAYER_STATE1_20;
    player->stateFlags3 |= PLAYER_STATE3_400000;
    Interface_StartTimer(TIMER_ID_MINIGAME_2, 60);

    if (self->unk_546 == 1) {
        func_809616E0(self, play);
    } else {
        self->unk_546 = 1;
    }

    play->unk_C533 = 30;
    func_80962F10(self);
}

void func_80962D60(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((fuKaiten->rotationSpeed < 100) || (fuKaiten->bounceHeight < 40.0f) || (fuKaiten->bounceSpeed < 600)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 100, 10, 5, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 600, 20, 10, 10);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 40.0f, 0.1f, 1.0f, 1.0f);
        return;
    }

    Audio_PlaySfx(NA_SE_SY_FOUND);
    player->stateFlags1 &= ~PLAYER_STATE1_20;
    player->stateFlags3 |= PLAYER_STATE3_400000;
    Interface_StartTimer(TIMER_ID_MINIGAME_2, 60);

    if (self->unk_546 == 1) {
        func_809616E0(self, play);
    } else {
        self->unk_546 = 1;
    }

    play->unk_C532 = 30;
    func_80962F10(self);
}

void func_80963630(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_22_10) && CHECK_WEEKEVENTREG(WEEKEVENTREG_22_20) && (CURRENT_DAY == 3) &&
            (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_22_40)) {
                Message_StartTextbox(play, 0x2884, &self->actor);
                self->unk_552 = 0x2884;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_HONEY_AND_DARLING_HEART_PIECE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_HONEY_AND_DARLING_HEART_PIECE);
                Message_StartTextbox(play, 0x2882, &self->actor);
                self->unk_552 = 0x2882;
            } else {
                Message_StartTextbox(play, 0x2881, &self->actor);
                self->unk_552 = 0x2881;
            }
        } else {
            Message_StartTextbox(play, 0x287F, &self->actor);
            self->unk_552 = 0x287F;
        }

        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actor.child->freezeTimer = 0;
        func_809628BC(self);

        if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
            switch (CURRENT_DAY) {
                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_10);
                    break;

                case 2:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_20);
                    break;

                case 3:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_40);
                    break;

                default:
                    break;
            }
        }
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        Message_BombersNotebookQueueEvent(play, 22, self->unk_552);
    } else {
        self->actor.child->freezeTimer = 15;
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 500.0f, PLAYER_IA_MINUS1);
    }
}
}
