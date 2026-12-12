/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's: frame 30 where mm's is 20 (DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd), and in
 * DmStk_StartTelescopeCutscene the day test reads `day <= 2` (mm: `< 3`) and CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's second argument (0 and 1; include/functions.h). */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd(DmStk* self, PlayState* play) {
    if ((play->csCtx.state != CS_STATE_IDLE) && (play->csCtx.curFrame > 30)) {
        self->actionFunc = DmStk_ClockTower_Idle;
    }
}

void DmStk_StartTelescopeCutscene(DmStk* self, PlayState* play) {
    s16 dayOneAndTwoCsId = self->actor.csId;
    s16 dayThreeCsId = CutsceneManager_GetAdditionalCsId(dayOneAndTwoCsId);
    s16 finalHoursCsId = CutsceneManager_GetAdditionalCsId(dayThreeCsId);
    s16 csId;

    if (gCommonData.save.day <= 2) {
        csId = dayOneAndTwoCsId;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLOCK_TOWER_OPENED) ||
               ((CURRENT_DAY == 3) && (CURRENT_TIME < CLOCK_TIME(6, 0)))) {
        csId = finalHoursCsId;
    } else {
        csId = dayThreeCsId;
    }

    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_Start(csId, &self->actor);
        Environment_StartTime();
        self->actionFunc = DmStk_DoNothing;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}

void DmStk_ClockTower_StartDropOcarinaCutscene(DmStk* self, PlayState* play) {
    if (CutsceneManager_IsNext(10, 0)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKIDS_DAMAGE);
        CutsceneManager_Start(10, &self->actor);
        self->actionFunc = DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd;
        self->actor.shape.rot.x = 0;
        self->actor.world.rot.x = self->actor.shape.rot.x;
        self->actor.shape.rot.y = self->actor.shape.rot.x;
        self->actor.world.rot.y = self->actor.shape.rot.x;
    } else {
        CutsceneManager_Queue(10, 1);
    }
}
}
