/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eventmgr.c. CutsceneManager_GetAdditionalCsId (0x43ECA8), in its own unit. MM3D tests the id's sign;
 * an id below 120 is a scene entry, and 120 and above index sGlobalCutsceneEntries. */
#include "global.h"

static inline CutsceneEntry* CutsceneManager_GetCutsceneEntryImpl(s16 csId) {
    CutsceneEntry* list;

    if (csId < 120) {
        list = sSceneCutsceneInfo.list;
    } else {
        list = sGlobalCutsceneEntries;
        csId -= 120;
    }
    return &list[csId];
}

extern "C" {

s16 CutsceneManager_GetAdditionalCsId(s16 csId) {
    if (csId < 0) {
        return CS_ID_NONE;
    }
    return CutsceneManager_GetCutsceneEntryImpl(csId)->additionalCsId;
}
}
