/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eventmgr.c. sCutsceneMgr is game data (symbols/data.csv), with mm's layout. MM3D's differences in
 * func_800F22C4: the screen test is for the 400x240 top screen with margins of 50 left and right, 30 at the top and 50
 * at the bottom (mm's 40 on every side of 320x240); the distance limit is 1000.0f (mm's 700.0f); the length test is
 * `length <= 8` (mm's `< 6`, scaled for 30 frames a second; the game compares with 8); and the x test is an `if` of
 * its own around the y and distance tests (with mm's single condition armcc does not fold the y range into one
 * unsigned compare, which the game does). */
#include "global.h"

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
} CutsceneManager; // size = 0x18

extern CutsceneManager sCutsceneMgr; // 0x00687C14

s32 func_800F22C4(s16 csId, Actor* actor) {
    f32 dist;
    s16 screenPosX;
    s16 screenPosY;

    if ((sCutsceneMgr.csId == CS_ID_NONE) || (csId == CS_ID_NONE)) {
        return 4;
    }

    Actor_GetScreenPos(sCutsceneMgr.play, actor, &screenPosX, &screenPosY);

    dist = OLib_Vec3fDist(&actor->focus.pos, &Play_GetCamera(sCutsceneMgr.play, sCutsceneMgr.subCamId)->eye);

    if ((screenPosX > 50) && (screenPosX < SCREEN_WIDTH - 50)) {
        if ((screenPosY > 30) && (screenPosY < SCREEN_HEIGHT - 50) && (dist < 1000.0f)) {
            return 1;
        }
    }
    if (sCutsceneMgr.length <= 8) {
        return 2;
    }
    if (csId == sCutsceneMgr.csId) {
        return 0;
    }
    return 3;
}

#ifdef NON_MATCHING
// 52 words off, two long. customValue's offset is hoisted into a callee-saved register, so the prologue saves r8
// and play is reached as base+4 then +0x94; the game adds 0x88 and loads +0x10.
// The scene's cutscene count and list, then the gap up to sCutsceneMgr. FindEntranceCsId addresses all three
// from this one base (0x687B8C); sCutsceneMgr stays its own symbol for the functions that name it.
typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ CutsceneEntry* list;
    /* 0x08 */ char unk_08[0x80];
    /* 0x88 */ CutsceneManager mgr;
} SceneCutsceneInfo;

extern SceneCutsceneInfo sSceneCutsceneInfo; // 0x00687B8C

s16 CutsceneManager_FindEntranceCsId(void) {
    s32 csId;

    for (csId = 0; csId < sSceneCutsceneInfo.count; csId++) {
        if (sSceneCutsceneInfo.list[csId].scriptIndex != -1) {
            PlayState* play = sSceneCutsceneInfo.mgr.play;

            if ((sSceneCutsceneInfo.list[csId].scriptIndex < play->csCtx.scriptListCount) &&
                (play->curSpawn == play->csCtx.scriptList[sSceneCutsceneInfo.list[csId].scriptIndex].spawn)) {
                return csId;
            }
        }
    }

    for (csId = 0; csId < sSceneCutsceneInfo.count; csId++) {
        if ((sSceneCutsceneInfo.list[csId].customValue >= 100) &&
            (sSceneCutsceneInfo.list[csId].customValue == (sSceneCutsceneInfo.mgr.play->curSpawn + 100))) {
            return csId;
        }
    }

    return -1;
}
#endif
}
