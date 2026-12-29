/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse_Game_Check/z_en_horse_game_check.c.
 * func_808F8CCC is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Horse_Game_Check/z_en_horse_game_check.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: FUN_005f2a68 is called on unk_CCC4 (0x3FBE60), and the camera's vectors are built at run time (0x3FBE14),
// where mm copies them from initializers. About 43 words off: the registers of the actor and of play (0x3FBDE8).
s32 func_808F8CCC(EnHorseGameCheck* self, PlayState* play2) {
    PlayState* play = play2;
    Vec3f mainCamEye;
    Vec3f mainCamAt;

    mainCamEye.x = -1262.0f;
    mainCamEye.y = 15.0f;
    mainCamEye.z = 780.0f;
    mainCamAt.x = -1262.0f;
    mainCamAt.y = -26.0f;
    mainCamAt.z = 470.0f;

    self->unk_164 = 0;
    self->unk_168 = 0;
    self->unk_174 = 0;

    if (GET_WEEKEVENTREG_HORSE_RACE_STATE != WEEKEVENTREG_HORSE_RACE_STATE_START) {
        Actor_Kill(&self->dyna.actor);
        return false;
    }

    Interface_StartTimer(TIMER_ID_MINIGAME_2, 0);
    FUN_005f2a68(play->unk_CCC4);
    play->interfaceCtx.minigameState = MINIGAME_STATE_COUNTDOWN_SETUP_3;

    self->horse1 = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_HORSE, -1149.0f, -106.0f, 470.0f, 0, 0x7FFF, 0,
                               ENHORSE_PARAMS(ENHORSE_PARAM_BANDIT, ENHORSE_4), 1);
    if (self->horse1 == NULL) {
        FUN_001835f8(D_00645F78, 1688);
    }

    self->horse2 = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_HORSE, -1376.0f, -106.0f, 470.0f, 0, 0x7FFF, 0,
                               ENHORSE_PARAMS(ENHORSE_PARAM_BANDIT, ENHORSE_5), 1);
    if (self->horse2 == NULL) {
        FUN_001835f8(D_00645F78, 1699);
    }

    self->unk_17C = -1;
    Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_FREE0);
    Play_SetCameraAtEye(play, CAM_ID_MAIN, &mainCamAt, &mainCamEye);
    Play_SetCameraFov(play, CAM_ID_MAIN, 45.0f);
    Environment_StopTime();
    return false;
}
#endif
}
