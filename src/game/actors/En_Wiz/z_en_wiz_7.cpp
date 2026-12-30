/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c.
 * EnWiz_SetupSecondPhaseCutscene. `this` is `self`; FUN_00575290 is mm's EnWiz_SecondPhaseCutscene. MM3D's:
 * - CutsceneManager_IsNext and CutsceneManager_Queue take 0 and 1 (0x30DADC, 0x30DBDC).
 * - It places the sub camera (0x30DB5C to 0x30DBB8), which mm does not: the eye goes 30 units from the player, at the
 *   yaw kept in introCutsceneCameraAngle (0x30DB7C), and it looks at the Wizrobe's focus. The eye's height is left as
 *   it is. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_SetupSecondPhaseCutscene(EnWiz* self, PlayState* play) {
    s16 secondPhaseCsId = CutsceneManager_GetAdditionalCsId(self->actor.csId);

    if (!CutsceneManager_IsNext(secondPhaseCsId, 0)) {
        CutsceneManager_Queue(secondPhaseCsId, 1);
    } else {
        Camera* subCam;
        Player* player;

        CutsceneManager_StartWithPlayerCsAndSetFlag(secondPhaseCsId, &self->actor);
        self->subCamId = CutsceneManager_GetCurrentSubCamId(secondPhaseCsId);
        self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
        EnWiz_ChangeAnim(self, EN_WIZ_ANIM_DANCE, false);
        self->action = EN_WIZ_ACTION_RUN_BETWEEN_PLATFORMS;
        self->nextPlatformIndex = 1;
        self->hasRunToEveryPlatform = false;
        Math_SmoothStepToS(&self->alpha, 255, 1, 5, 0);

        subCam = Play_GetCamera(play, self->subCamId);
        player = GET_PLAYER(play);
        self->introCutsceneCameraAngle = -self->actor.yawTowardsPlayer;
        subCam->eye.x = player->actor.world.pos.x + Math_SinS(self->introCutsceneCameraAngle) * 30.0f;
        subCam->eye.z = player->actor.world.pos.z + Math_CosS(self->introCutsceneCameraAngle) * 30.0f;
        Math_Vec3f_Copy(&subCam->at, &self->actor.focus.pos);

        self->actionFunc = FUN_00575290;
    }
}
}
