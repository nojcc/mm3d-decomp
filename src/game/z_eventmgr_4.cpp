/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eventmgr.c.
 * CutsceneManager_StoreCamera, in its own unit so the matched functions stay as they are; also
 * CutsceneManager_GetCurrentCsId, CutsceneManager_GetCurrentSubCamId and FUN_004de8a4 (mm's
 * CutsceneManager_SetReturnCamera), unchanged. CutsceneManager_Queue (NON_MATCHING) takes MM3D's second argument:
 * when it is nonzero, it also calls FUN_00231fc8 on the player with 8.
 * sCutsceneMgr keeps mm's layout. */
#include "global.h"

#include <string.h>

extern "C" {

typedef struct CutsceneManager {
    /* 0x00 */ s16 csId;
    /* 0x02 */ s16 length;
    /* 0x04 */ s16 endCsId;
    /* 0x06 */ s16 subCamId;
    /* 0x08 */ Actor* targetActor;
    /* 0x0C */ s32 startMethod;
    /* 0x10 */ PlayState* play;
    /* 0x14 */ s16 retCamId;
    /* 0x16 */ s16 isCameraStored;
} CutsceneManager;

extern CutsceneManager sCutsceneMgr;
extern u8 sWaitingCutsceneList[16];

void CutsceneManager_StoreCamera(Camera* camera) {
    if (camera != NULL) {
        memcpy(&sCutsceneMgr.play->subCameras[2], camera, sizeof(Camera));
        sCutsceneMgr.play->subCameras[2].camId = camera->camId;
        Camera_ChangeStatus(&sCutsceneMgr.play->subCameras[2], CAM_STATUS_INACTIVE);
        sCutsceneMgr.isCameraStored = true;
    }
}

s16 CutsceneManager_GetCurrentCsId(void) {
    return sCutsceneMgr.csId;
}

s16 CutsceneManager_GetCurrentSubCamId(s16 csId) {
    return sCutsceneMgr.subCamId;
}

void FUN_004de8a4(s16 camId) {
    sCutsceneMgr.retCamId = camId;
}

#ifdef NON_MATCHING
// armcc indexes the byte twice (ldrb/strb [list, csId asr #3]) and needs r4 and r5; the game forms the byte's
// address once. The id test is `csId >= 0` (the game's blt), where mm tests `csId > CS_ID_NONE`.
void CutsceneManager_Queue(s16 csId, s32 arg1) {
    if (csId >= 0) {
        sWaitingCutsceneList[csId >> 3] |= 1 << (csId & 7);
        if (arg1) {
            FUN_00231fc8(GET_PLAYER(sCutsceneMgr.play), 8);
        }
    }
}
#endif
}
