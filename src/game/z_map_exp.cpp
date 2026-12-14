/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_map_exp.c.
 * Map_IsInBossScene. The dungeon test is inlined. The scene is play->sceneNum. */
#include "global.h"

extern "C" {

s16 Play_GetOriginalSceneId(s16 sceneId);

static s32 Map_GetDungeonSceneIndexForBoss(PlayState* play) {
    static s32 sBossSceneIds[] = {
        SCENE_MITURIN_BS,
        SCENE_HAKUGIN_BS,
        SCENE_SEA_BS,
        SCENE_INISIE_BS,
    };
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sBossSceneIds); i++) {
        if (Play_GetOriginalSceneId(play->sceneNum) == sBossSceneIds[i]) {
            return i;
        }
    }

    return -1;
}

s32 Map_IsInBossScene(PlayState* play) {
    if (Map_GetDungeonSceneIndexForBoss(play) == -1) {
        return false;
    }

    return true;
}
}
