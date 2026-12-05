// Scenes: the scene table, dungeons and static collision budgets (docs/formats/scene_files.md).
#ifndef MM3D_Z3DSCENE_H
#define MM3D_Z3DSCENE_H

#include "types.h"

// BgCheck_Allocate's budget for a scene's static collision (docs/formats/scene_files.md).
#define BGCHECK_SUBDIV_OVERLAP 50
#define BGCHECK_SUBDIV_MIN 150
#define BGCHECK_LOOKUP_SIZE 6
#define BGCHECK_SSNODE_SIZE 4
#define BGCHECK_SSNODE_NULL 0xFFFF
#define BGCHECK_POLY_ID_MAX 0x7FFF
#define BGCHECK_DYNA_POLY_SIZE 20
#define BGCHECK_DYNA_VTX_SIZE 6
#define BGCHECK_CONTEXT_SIZE 0x1600
#define BGCHECK_MEMSIZE 0x40000
// The scenes of sBgCheckSpotScenes.
#define BGCHECK_SPOT_SUBDIV_XZ 32
#define BGCHECK_SPOT_SUBDIV_Y 8
#define BGCHECK_SPOT_DYNA_NODES 1000
#define BGCHECK_SPOT_DYNA_POLYS 512
#define BGCHECK_SPOT_DYNA_VTX 512
// Every other scene; sBgCheckSceneDyna and sBgCheckSceneSubdiv name the exceptions.
#define BGCHECK_SUBDIV_XZ 16
#define BGCHECK_SUBDIV_Y 4
#define BGCHECK_DYNA_NODES 1000
#define BGCHECK_DYNA_POLYS 600
#define BGCHECK_DYNA_VTX 600

#define BGCHECK_SPOT_SCENE_COUNT 1
#define BGCHECK_SCENE_DYNA_COUNT 1
#define BGCHECK_SCENE_SUBDIV_COUNT 3

typedef struct BgCheckSceneDyna {
    /* 0x00 */ int16_t sceneId;
    /* 0x02 */ int16_t polyNodesMax;
    /* 0x04 */ int16_t polyListMax;
    /* 0x06 */ int16_t vtxListMax;
} BgCheckSceneDyna; // size = 0x8

typedef struct BgCheckSceneSubdiv {
    /* 0x00 */ int16_t sceneId;
    /* 0x02 */ int16_t subdivAmount[3];
    /* 0x08 */ int32_t nodeListMax;
} BgCheckSceneSubdiv; // size = 0xC

extern int16_t sBgCheckSpotScenes[BGCHECK_SPOT_SCENE_COUNT];               // 0x0065C330
extern BgCheckSceneDyna sBgCheckSceneDyna[BGCHECK_SCENE_DYNA_COUNT];       // 0x0065C332
extern BgCheckSceneSubdiv sBgCheckSceneSubdiv[BGCHECK_SCENE_SUBDIV_COUNT]; // 0x0065C3EC

// Scene files by scene id.
#define SCENE_TABLE_COUNT 117

typedef struct SceneTableEntry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ char infoPath[0x34];
    /* 0x3C */ char archivePath[0x34];
} SceneTableEntry; // size = 0x70

extern SceneTableEntry gSceneTable[SCENE_TABLE_COUNT]; // 0x0069B340

// SaveData.dungeonKeys' index, and the scenes of each dungeon (PlayState.sceneNum).
#define DUNGEON_INDEX_WOODFALL_TEMPLE 0
#define DUNGEON_INDEX_SNOWHEAD_TEMPLE 1
#define DUNGEON_INDEX_GREAT_BAY_TEMPLE 2
#define DUNGEON_INDEX_STONE_TOWER_TEMPLE 3
#define SCENE_WOODFALL_TEMPLE 0x1B
#define SCENE_SNOWHEAD_TEMPLE 0x21
#define SCENE_GREAT_BAY_TEMPLE 0x49
#define SCENE_STONE_TOWER_TEMPLE 0x16
#define SCENE_STONE_TOWER_TEMPLE_INVERTED 0x18

#endif
