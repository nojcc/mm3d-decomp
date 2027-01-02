/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * FUN_00432178 (0x432178) is mm's EnTakaraya_Init with EnTakaraya_SetupWait (in the header) and func_80ADF6DC (static
 * here) inlined. `this` is `self`. MM3D's: the skeleton is the archive's CMB 1 (0x4321A8 to 0x43221C) with face
 * animation 1 (0x43223C); no textures are converted; FUN_003db6a8 stands where mm calls Audio_StopSubBgm (0x4322AC);
 * the animations are indices, 9 for mm's object_bg_Anim_001384 and 12 for object_bg_Anim_00AD98; and unk_DDE is set
 * where the minigame timer is not in TIMER_STATE_6 and the kickout time has not passed (0x432364). The current
 * animation is read with the getter FUN_00610858 (0x432284). func_80ADF6DC sets the talk flag before eyeTexIndex
 * (0x432348, 0x43234C); mm sets eyeTexIndex first. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

static InitChainEntry sInitChain[] = {
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_6, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 1000, ICHAIN_STOP),
};

extern "C" {

static void func_80ADF6DC(EnTakaraya* self) {
    FUN_00512ba4(&self->skelAnime, 9);
    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    self->eyeTexIndex = 0;
    self->actionFunc = func_80ADF730;
}

void FUN_00432178(Actor* thisx, PlayState* play) {
    EnTakaraya* self = (EnTakaraya*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, -60.0f, NULL, 0.0f);

    ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), self->actor.unk_17C, 10,
                 self->jointTable, self->morphTable, 23);
    SkelAnime_SetFaceAnimations(self->unk_BDC, &self->skelAnime, 1, -1, -1);

    self->switchFlag = EN_TAKARAYA_GET_SWITCH_FLAG(thisx);
    thisx->params &= 0xFF;

    self->eyeTexIndex = 2;
    if (gCommonData.entrance == ENTRANCE(TREASURE_CHEST_SHOP, 1)) {
        FUN_003db6a8();
        if (gCommonData.timerStates[TIMER_ID_MINIGAME_2] == TIMER_STATE_6) {
            self->actor.textId = 0x77A;
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
            func_80ADF6DC(self);
        } else {
            self->actor.textId = 0x77C;
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED);
                EnTakaraya_SetupWait(self);
            } else {
                self->unk_DDE = 1;
                func_80ADF6DC(self);
            }
        }
    } else {
        EnTakaraya_SetupWait(self);
    }
}
}
