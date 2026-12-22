/* armcc 5.04 b82 matched TU. */
/* FUN_001ad9f4 (0x1AD9F4), mm's CutsceneCamera_SetState (Cutscene_ProcessCommands calls it). From zeldaret/mm
 * (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/cutscene_camera.c. Body unchanged, but for CS_CAM_STATE_UPDATE_ALL, which is 0. */
#include "global.h"

extern "C" {

extern CutsceneCamera* sCurCsCamera;

void FUN_001ad9f4(s16 state) {
    if (sCurCsCamera->state == 0) {
        sCurCsCamera->state = state;
    }
}
}
