/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_map_exp.c.
 * Map_GetDungeonSceneIndex and Map_IsInBossScene. The scene is play->sceneNum. Map_GetDungeonSceneIndex calls
 * Play_GetOriginalSceneId once, before its loop (mm calls it in the loop); armcc unrolls the loop. Map_IsInBossScene's
 * dungeon test is inlined. Map_GetDungeonSceneIndexForDungeon is mm's as it is; the game has no copy (no code loads its
 * table's address, symbols/removed.csv), but its table sits between the other two in the unit's .data.
 * Map_InitRoomData takes a third argument, passed with play to FUN_0018e9f0, where mm calls MapDisp_SwapRooms
 * (0x2248D0); it has no dungeon test (0x2248DC to 0x224910), and in the two Stone Tower Temple scenes it also calls
 * FUN_00169118 (0x22491C to 0x224960). Map_Update has no L button toggle (0x183644), dungeon test (0x183660) or boss
 * scene branch (0x18366C). FUN_001ae848 and FUN_001b2548 stand where mm calls MapDisp_Update and
 * MapDisp_GetPlayerStorey (0x183644, 0x183660), and the second takes no height. The pause test is on play and a flag
 * (0x183648 to 0x183658), floor is an s32 (0x183668), and the floors are in unk_1C (0x183698), unk_14 in mm. */
#include "global.h"
#include "unk_6891ec.h"
#include "z3Dregs.h"

extern "C" {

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

void Map_InitRoomData(PlayState* play, s16 room, s32 arg2) {
    s32 mapIndex = gCommonData.mapIndex;
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    FUN_0018e9f0(play, room, arg2);

    if (room >= 0) {
        gCommonData.save.permanentSceneFlags[Play_GetOriginalSceneId(play->sceneNum)].rooms |= gBitFlags[room];
        interfaceCtx->mapRoomNum = room;
        interfaceCtx->dungeonSceneIndex = mapIndex;

        switch (play->sceneNum) {
            case SCENE_INISIE_N:
                FUN_00169118(FUN_00169074(), 1, room, 1);
                break;
            case SCENE_INISIE_R:
                FUN_00169118(FUN_00169074(), 2, room, 1);
                break;
        }
    } else {
        interfaceCtx->mapRoomNum = 0;
    }

    if (gCommonData.sunsSongState != SUNSSONG_SPEED_TIME) {
        gCommonData.sunsSongState = SUNSSONG_INACTIVE;
    }
}

void Map_Update(PlayState* play) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;
    s32 floor;

    FUN_001ae848(play);

    if (play == NULL || !(play->unk_0AAC & 1)) {
        floor = FUN_001b2548();
        if (floor != -1) {
            gCommonData.save.permanentSceneFlags[Play_GetOriginalSceneId(play->sceneNum)].unk_1C |=
                gBitFlags[FLOOR_INDEX_MAX - floor];
            R_PLAYER_FLOOR_REVERSE_INDEX = FLOOR_INDEX_MAX - floor;
            if (interfaceCtx->mapRoomNum != D_006891EC.lastRoomNum) {
                D_006891EC.lastRoomNum = interfaceCtx->mapRoomNum;
            }
        }
    }
}
}
