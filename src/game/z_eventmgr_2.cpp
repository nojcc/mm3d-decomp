/* armcc 5.04 b82. NON_MATCHING: see CutsceneManager_Stop. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eventmgr.c.
 * CutsceneManager_Stop, in its own unit so z_eventmgr.cpp stays as it is.
 * A cutscene id below 120 is a scene entry; 120 and above index sGlobalCutsceneEntries.
 * CS_ID_GLOBAL_END is 0x7F. */
#include "global.h"

#define CS_ID_GLOBAL_END 0x7F
#define CS_SCRIPT_ID_NONE (-1)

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

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ CutsceneEntry* list;
} SceneCutsceneInfo;

extern CutsceneManager sCutsceneMgr;
extern SceneCutsceneInfo sSceneCutsceneInfo;
extern CutsceneEntry sGlobalCutsceneEntries[];

#ifdef NON_MATCHING
// 19 off, one short. The id test compares with -1 where the game tests the sign, and a scene entry is
// loaded from sSceneCutsceneInfo where the game subtracts 0x88 from the manager.
s16 CutsceneManager_Stop(s16 csId) {
    CutsceneEntry* csEntry;

    if (csId <= CS_ID_NONE) {
        return csId;
    }

    if (sCutsceneMgr.csId < 120) {
        csEntry = &sSceneCutsceneInfo.list[sCutsceneMgr.csId];
    } else {
        csEntry = &sGlobalCutsceneEntries[sCutsceneMgr.csId - 120];
    }
    if ((sCutsceneMgr.length > 0) && (csEntry->scriptIndex == CS_SCRIPT_ID_NONE)) {
        return -2;
    }
    if ((csId != CS_ID_GLOBAL_END) && (csEntry->scriptIndex != CS_SCRIPT_ID_NONE)) {
        return -3;
    }
    if (csId == CS_ID_GLOBAL_END) {
        csId = sCutsceneMgr.csId;
    }
    if (csId == sCutsceneMgr.csId) {
        sCutsceneMgr.endCsId = sCutsceneMgr.csId;
        return sCutsceneMgr.endCsId;
    }
    return -1;
}
#endif
}
