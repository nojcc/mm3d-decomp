/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test7/z_en_test7.c.
 * FUN_003c0754 (0x3C0754) is mm's EnTest7_StartArriveCsSkip, with mm's EnTest7_SetupAction written out. MM3D's:
 * the timer is 60 where mm has 40 (0x3C07E8), the camera is placed by FUN_0061c0c4 (0x3C0804), and FUN_0061c1e0 is told
 * whether the scene isn't SCENE_F40 (0x3C0808 to 0x3C0820). EnTest7_UpdateSubCamArrivalCs3 is static: MM3D inlines it
 * (0x3C07F0 to 0x3C0804). CopyVec3f copies the camera's eye and at through core registers, as the game does (0x3C07A4
 * to 0x3C07E4). */
#include "copy_vec3f.h"
#include "game/actors/En_Test7/z_en_test7.h"

extern "C" {

static void EnTest7_UpdateSubCamArrivalCs3(EnTest7* self, PlayState* play) {
    Camera* subCam =
        Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(play->playerCsIds[PLAYER_CS_ID_SONG_WARP]));

    FUN_0061c0c4(subCam);
}

void FUN_003c0754(EnTest7* self, PlayState* play) {
    Camera* subCam;

    if (!CutsceneManager_IsNext(play->playerCsIds[PLAYER_CS_ID_SONG_WARP], 0)) {
        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_SONG_WARP], 1);
    } else {
        CutsceneManager_Start(play->playerCsIds[PLAYER_CS_ID_SONG_WARP], NULL);
        self->actionFunc = EnTest7_ArriveCsPart2;

        subCam = Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(play->playerCsIds[PLAYER_CS_ID_SONG_WARP]));
        CopyVec3f(&self->subCamEye, &subCam->eye);
        CopyVec3f(&self->subCamAt, &subCam->at);
        self->timer = 60;

        EnTest7_UpdateSubCamArrivalCs3(self, play);
        FUN_0061c1e0(subCam, play->sceneNum != SCENE_F40);
    }
}
}
