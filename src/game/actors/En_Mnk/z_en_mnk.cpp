/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - mm's PictoActor is the actor (self->actor for mm's this->picto.actor);
 * - EnMnk_Monkey_SetAnim is static, as the game inlines it, and defined after its caller: defined before it,
 *   armcc sets up EnMnk_Monkey_ChangeAnim's arguments in another order.
 * EnMnk_MonkeyHanging_Dunk2 and EnMnk_MonkeyHanging_Dunk, with EnMnk_MonkeyHanging_MakeSplash (static: MM3D inlines
 * it) and mm's two splash colours, the file's data.
 * In Dunk2 and Dunk (0x3E0DA0, 0x3EB8F8), MM3D's differences:
 * - mm's 0x320 a frame is 0x215 (0x3E0DE4, 0x3EB93C);
 * - mm's 0.01f is 0.01f * 2.0f / 3.0f (0x3E0E6C, 0x3EB9D0);
 * - the splash comes with 15 frames left, mm's 10 (0x3E0DE0, 0x3EB938);
 * - the wait after is 30, mm's 20 (0x3E0E58, 0x3EB9BC);
 * - Dunk plays no sound while the cutscene is 16 (0x3EB95C).
 * MM3D's wait in EnMnk_MonkeyHanging_PauseDuringDunk2 and PauseDuringDunk, which Dunk2 and Dunk set, is 90, mm's
 * 60 (0x43E2E0, 0x44678C). Their next actions, FUN_0037406c and FUN_00384f70, are mm's RaiseFromDunk2 and
 * RaiseFromDunk, and FUN_004b0f90 is EnMnk_MonkeyHanging_ChangeAnim.
 * EnMnk_Monkey_TalkAfterSaved is mm's; it reads the text id through Message_GetCurrentTextId. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex);

Color_RGBA8 sMonkeyHangingSplashPrimColor = { 255, 255, 155, 255 };
Color_RGBA8 sMonkeyHangingSplashEnvColor = { 255, 100, 0, 255 };

void EnMnk_Monkey_WaitToTalkAfterSaved(EnMnk* self, PlayState* play) {
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    SkelAnime_Update(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnMnk_Monkey_TalkAfterSaved;
        EnMnk_Monkey_SetAnim(self, 7);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

static void EnMnk_MonkeyHanging_MakeSplash(EnMnk* self, PlayState* play) {
    Vec3f effSpawnPos;

    Math_Vec3f_Copy(&effSpawnPos, &self->actor.focus.pos);
    effSpawnPos.y += 20.0f;
    EffectSsGSplash_Spawn(play, &effSpawnPos, &sMonkeyHangingSplashPrimColor, &sMonkeyHangingSplashEnvColor, 0, 300);
}

void EnMnk_MonkeyHanging_Dunk2(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 += 0x215;
        self->approachPlayerRadius += 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
        if (self->unk_3C8 == 15) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_BOMB_DROP_WATER);
            EnMnk_MonkeyHanging_MakeSplash(self, play);
        }
    } else {
        self->unk_3C8 = 30;
        self->actionFunc = EnMnk_MonkeyHanging_PauseDuringDunk2;
    }
}

void EnMnk_MonkeyHanging_Dunk(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 += 0x215;
        self->approachPlayerRadius += 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
        if (self->unk_3C8 == 15) {
            if (CutsceneManager_GetCurrentCsId() != 16) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_BOMB_DROP_WATER);
            }
            EnMnk_MonkeyHanging_MakeSplash(self, play);
        }
    } else {
        self->unk_3C8 = 30;
        self->actionFunc = EnMnk_MonkeyHanging_PauseDuringDunk;
    }
}

void EnMnk_MonkeyHanging_PauseDuringDunk2(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);
    if (self->unk_3C8 > 0) {
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 90;
        self->actionFunc = FUN_0037406c;
        FUN_004b0f90(self, MONKEY_HANGING_ANIM_RISE, ANIMMODE_ONCE, -5.0f);
        self->unk_3E0 = 3;
    }
}

void EnMnk_MonkeyHanging_PauseDuringDunk(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);
    if (self->unk_3C8 > 0) {
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 90;
        self->actionFunc = FUN_00384f70;
        FUN_004b0f90(self, MONKEY_HANGING_ANIM_RISE, ANIMMODE_ONCE, -5.0f);
        self->unk_3E0 = 3;
    }
}

void EnMnk_Monkey_TalkAfterSaved(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x8E5:
                Message_ContinueTextbox(play, 0x8E6);
                EnMnk_Monkey_SetAnim(self, 3);
                break;

            case 0x8E6:
                Message_ContinueTextbox(play, 0x8E7);
                EnMnk_Monkey_SetAnim(self, 5);
                break;

            case 0x8E7:
                Message_CloseTextbox(play);
                self->actionFunc = EnMnk_Monkey_WaitToTalkAfterSaved;
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            default:
                break;
        }
    }
}
}
