/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_map_exp.c.
 * Map_GetDungeonSceneIndex and Map_IsInBossScene. The scene is play->sceneNum. Map_GetDungeonSceneIndex calls
 * Play_GetOriginalSceneId once, before its loop (mm calls it in the loop); armcc unrolls the loop. Map_IsInBossScene's
 * dungeon test is inlined. Map_GetDungeonSceneIndexForDungeon is mm's as it is; the game has no copy (no code loads its
 * table's address, symbols/removed.csv), but its table sits between the other two in the unit's .data. */
#include "global.h"

extern "C" {

s16 Play_GetOriginalSceneId(s16 sceneId);

s32 Map_GetDungeonSceneIndex(PlayState* play) {
    static s32 sDungeonAndBossSceneIds[] = {
        SCENE_MITURIN,    // DUNGEON_SCENE_INDEX_WOODFALL_TEMPLE
        SCENE_HAKUGIN,    // DUNGEON_SCENE_INDEX_SNOWHEAD_TEMPLE
        SCENE_SEA,        // DUNGEON_SCENE_INDEX_GREAT_BAY_TEMPLE
        SCENE_INISIE_N,   // DUNGEON_SCENE_INDEX_STONE_TOWER_TEMPLE
        SCENE_INISIE_R,   // Play_GetOriginalSceneId converts play->sceneNum to SCENE_INISIE_N, returning
                          // DUNGEON_SCENE_INDEX_STONE_TOWER_TEMPLE
        SCENE_MITURIN_BS, // DUNGEON_SCENE_INDEX_WOODFALL_TEMPLE_BOSS
        SCENE_HAKUGIN_BS, // DUNGEON_SCENE_INDEX_SNOWHEAD_TEMPLE_BOSS
        SCENE_SEA_BS,     // DUNGEON_SCENE_INDEX_GREAT_BAY_TEMPLE_BOSS
        SCENE_INISIE_BS,  // DUNGEON_SCENE_INDEX_STONE_TOWER_TEMPLE_BOSS
    };
    s32 sceneId = Play_GetOriginalSceneId(play->sceneNum);
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sDungeonAndBossSceneIds); i++) {
        if (sceneId == sDungeonAndBossSceneIds[i]) {
            return i;
        }
    }

    return -1;
}

s32 Map_GetDungeonSceneIndexForDungeon(PlayState* play) {
    static s32 sDungeonSceneIds[] = {
        SCENE_MITURIN,  // DUNGEON_SCENE_INDEX_WOODFALL_TEMPLE
        SCENE_HAKUGIN,  // DUNGEON_SCENE_INDEX_SNOWHEAD_TEMPLE
        SCENE_SEA,      // DUNGEON_SCENE_INDEX_GREAT_BAY_TEMPLE
        SCENE_INISIE_N, // DUNGEON_SCENE_INDEX_STONE_TOWER_TEMPLE
        SCENE_INISIE_R, // Play_GetOriginalSceneId converts play->sceneNum to SCENE_INISIE_N, returning
                        // DUNGEON_SCENE_INDEX_STONE_TOWER_TEMPLE
    };
    s32 i;

    for (i = 0; i < ARRAY_COUNT(sDungeonSceneIds); i++) {
        if (Play_GetOriginalSceneId(play->sceneNum) == sDungeonSceneIds[i]) {
            return i;
        }
    }

    return -1;
}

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
