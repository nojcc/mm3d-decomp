/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. func_80ADF608 is static: MM3D inlines it into func_80ADF520, whose
 * timer of 75 is mm's 50 scaled for 30 frames a second. MM3D's timers count down to zero or below, where mm tests for
 * TIMER_STATE_OFF. func_80ADF338 inlines func_80ADF4E0 (static here) and scales mm's frames by 1.5: the camera pulls
 * in once the timer is 38 or less (mm: under 26), over 38 frames (1/38 where mm has 0.04), and the cutscene ends below
 * 218 (mm: 145); MM3D tests `> 38` (mm `>= 26`) and multiplies the distance by the sine, not the sine by it. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

#ifdef NON_MATCHING
// func_80ADF520: 15 words off, 2 instructions long. MM3D loads the minigame timer's address whole from the literal pool
// (0x778748); armcc here reaches it from gCommonData with an offset in a register.
static void func_80ADF608(EnTakaraya* self, PlayState* play) {
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
    self->unk2AD = true;
    self->actionFunc = func_80ADF654;
}

void func_80ADF520(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (!Play_InCsMode(play)) {
        if (Flags_GetTreasure(play, self->actor.params)) {
            Flags_SetSwitch(play, self->formSwitchFlag);
            play->actorCtx.sceneFlags.chest &= ~TAKARAYA_GET_TREASURE_FLAG(&self->actor);
            self->timer = 0;
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_6;
            func_80ADF608(self, play);
        } else if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] <= 0) {
            self->timer = 75;
            Message_StartTextbox(play, 0x77D, &self->actor);
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
            func_80ADF608(self, play);
        }
    }
}
#endif

static void func_80ADF4E0(EnTakaraya* self) {
    Interface_StartTimer(TIMER_ID_MINIGAME_2, 45);
    self->timer = 1;
    self->actionFunc = func_80ADF520;
}

void func_80ADF338(EnTakaraya* self, PlayState* play) {
    Actor* chest = play->actorCtx.actorLists[ACTORCAT_CHEST].head;
    Player* player = GET_PLAYER(play);
    Vec3f subCamEye;
    Vec3f subCamAt;
    f32 sp2C;
    s16 subCamId;

    FUN_004cfab0(&self->skelAnime);
    if ((CutsceneManager_GetCurrentCsId() == self->actor.csId) && (chest != NULL)) {
        self->timer--;
        subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
        if (self->timer > 38) {
            sp2C = 250.0f;
        } else {
            sp2C = ((chest->xzDistToPlayer - 250.0f) * (38 - self->timer) * (1.0f / 38.0f)) + 250.0f;
        }
        subCamEye.x = chest->world.pos.x + (sp2C * Math_SinS(chest->yawTowardsPlayer));
        subCamEye.y = player->actor.world.pos.y + 120.0f;
        subCamEye.z = chest->world.pos.z + (sp2C * Math_CosS(chest->yawTowardsPlayer));
        subCamAt.x = subCamEye.x - (Math_SinS(chest->yawTowardsPlayer) * 250.0f);
        subCamAt.y = subCamEye.y - 90.0f;
        subCamAt.z = subCamEye.z - (Math_CosS(chest->yawTowardsPlayer) * 250.0f);
        Play_SetCameraAtEye(play, subCamId, &subCamAt, &subCamEye);
    } else if (self->timer < 218) {
        func_80ADF4E0(self);
    }
}
}
