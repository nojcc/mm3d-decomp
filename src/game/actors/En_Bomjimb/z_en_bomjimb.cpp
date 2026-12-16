/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, ABS where mm has ABS_ALT
 * (func_80C0201C), and MM3D's func_80C02BCC and func_80C02DAC: they hold the player with freezeTimer 5 where mm's
 * is 3 (20 fps to 30 fps); when the player walks away, func_80C02BCC calls FUN_00508428 once unk_2C8 is 3 or more,
 * where mm always calls func_80C01494. FUN_00508428 is MM3D's own: like mm's func_80C01FD4 it plays ENBOMJIMB_ANIM_SIT
 * and sets unk_2CA to 4, but it sets cullingVolumeDistance and cullingVolumeScale (1000, 350) and the byte at +0xBA
 * (0xFF) where func_80C01FD4 sets textId, and its action is 0x4E7A50, not func_80C0201C. func_80C02A14 holds the player
 * with freezeTimer 5 where mm's is 3 (20 fps to 30 fps), tests the animation's end with FUN_0022dc60(&skelAnime,
 * animEndFrame, 2.0f / 3) where mm compares curFrame with animEndFrame (mm's unused curFrame local is gone), and
 * Animation_OnFrame is FUN_004cfac0(&skelAnime, 7.0f, 2.0f / 3); it moves on once bombersCaughtNum > 4 (mm: >= 5).
 * func_80C01FD4 and func_80C02CA4 are static: MM3D inlines them; func_80C02CA4 clears play->unk_C535 after setting
 * transitionType. func_80C013B4's func_80C0267C and func_80C012E0 are static (MM3D inlines them); func_80C0267C plays
 * the MM3D-only sound 0x1000425 after turning to the player, and sets unk_2AE to 60 (mm's 40, scaled for 30 fps).
 */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"

extern "C" {

void func_80C0201C(EnBomjimb* self, PlayState* play) {
    s16 abs = ABS(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->unk_290 = 0;
    if ((self->actor.xzDistToPlayer < 200.0f) && (abs < 0x61A8)) {
        self->unk_290 = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
        if (self->unk_290 > 10000) {
            self->unk_290 = 10000;
        } else if (self->unk_290 < -10000) {
            self->unk_290 = -10000;
        }
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_2CA = 10;
        self->actionFunc = func_80C02A14;
    } else {
        Actor_OfferTalk(&self->actor, play, 40.0f);
    }
}

void func_80C02BCC(EnBomjimb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0x1388, 0);
    if (self->unk_2C0 == 0) {
        player->actor.freezeTimer = 5;
        if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            Message_CloseTextbox(play);
            self->unk_2C0 = 1;
            player->stateFlags1 &= ~PLAYER_STATE1_10000000;
        }
    } else if (self->actor.xzDistToPlayer > 200.0f) {
        if (self->unk_2C8 < 3) {
            func_80C01494(self);
        } else {
            FUN_00508428(self);
        }
    }
}

static void func_80C01FD4(EnBomjimb* self) {
    self->actor.textId = 0x72D;
    EnBomjimb_ChangeAnim(self, ENBOMJIMB_ANIM_SIT, 1.0f);
    self->unk_2CA = 4;
    self->actionFunc = func_80C0201C;
}

static void func_80C02CA4(EnBomjimb* self, PlayState* play) {
    if (BREG(13) == 0) {
        play->nextEntrance = play->setupExitList[self->unk_2B2];
        gCommonData.nextCutsceneIndex = 0;
        Scene_SetExitFade(play);
        play->transitionTrigger = TRANS_TRIGGER_START;
    } else {
        play->nextEntrance = Entrance_CreateFromSpawn(5);
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = TRANS_TYPE_86;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
    }
    SET_WEEKEVENTREG(WEEKEVENTREG_75_40);
    SET_WEEKEVENTREG(WEEKEVENTREG_83_04);
    self->actionFunc = func_80C02DAC;
}

void func_80C02A14(EnBomjimb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->animIndex == ENBOMJIMB_ANIM_CAUGHT) {
        player->actor.freezeTimer = 5;
        if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
            EnBomjimb_ChangeAnim(self, ENBOMJIMB_ANIM_SIT, 1.0f);
        }
        return;
    }

    if ((self->unk_2CA == 8) && (self->animIndex == ENBOMJIMB_ANIM_SIT)) {
        player->actor.freezeTimer = 5;
        if (self->unk_2E0 == 0) {
            if (FUN_004cfac0(&self->skelAnime, 7.0f, 2.0f / 3)) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_HUMAN_BOUND);
                self->unk_2E0 = 1;
            }
        }
    }

    if ((self->animIndex == ENBOMJIMB_ANIM_TAUNT) && (self->unk_2CA == 8)) {
        player->actor.freezeTimer = 5;
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if ((self->unk_2CA == 8) && (gCommonData.save.bombersCaughtNum > 4)) {
            func_80C02CA4(self, play);
        } else {
            if (self->unk_2CA == 8) {
                player->stateFlags1 &= ~PLAYER_STATE1_10000000;
            }
            func_80C01FD4(self);
        }
    }
}

static void func_80C012E0(EnBomjimb* self) {
    self->unk_2C0 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 = 0;
    self->unk_2CC = 0;
    self->unk_290 = 0;
}

static void func_80C0267C(EnBomjimb* self) {
    func_80C012E0(self);
    EnBomjimb_ChangeAnim(self, ENBOMJIMB_ANIM_DAZED, 1.0f);
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, 0x1000425); // MM3D's; mm plays no sound here
    self->unk_2AE = 60;
    self->unk_2C2 = 0;
    self->unk_2C4 = (s32)Rand_ZeroFloat(60.0f) + 20;
    self->unk_2CA = 7;
    self->actionFunc = func_80C02704;
}

s32 func_80C013B4(EnBomjimb* self) {
    if (self->collider.base.acFlags & AC_HIT) {
        func_80C0267C(self);
        return true;
    }
    return false;
}

void func_80C02DAC(EnBomjimb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->actor.freezeTimer = 5;
}
}
