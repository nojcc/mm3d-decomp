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
    /* 0x00 */ char infoPath[0x30];
    /* 0x30 */ u32 infoSize;
    /* 0x34 */ char archivePath[0x30];
    /* 0x64 */ u32 archiveSize;
    /* 0x68 */ u16 titleTextId; // mm's
    /* 0x6A */ char unk_6A[0x6];
} SceneTableEntry; // size = 0x70

extern SceneTableEntry gSceneTable[SCENE_TABLE_COUNT]; // 0x0069B348

// A scene or room file's commands: a list that FUN_00160bc4 runs up to code 0x14, each through its handler in
// D_00692758. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64scene.h, as far as the matched handlers read
// them. Where mm has a segmented address, MM3D has an offset from the file's first command.
#define SCENE_CMD_FLAG_RELOCATED (1 << 0) // the file's offsets that the command leads to are addresses by now

typedef struct SCmdBase {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u16 flags; // SCENE_CMD_FLAG_*
    /* 0x4 */ u32 data2;
} SCmdBase; // size = 0x8

typedef struct SCmdRoomList {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 num;
    /* 0x4 */ u32 offset;
} SCmdRoomList; // size = 0x8

typedef struct SCmdWindSettings {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ s8 x;
    /* 0x5 */ s8 y;
    /* 0x6 */ s8 z;
    /* 0x7 */ u8 speed;
} SCmdWindSettings; // size = 0x8

typedef struct SCmdRoomBehavior {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 gpFlag1;
    /* 0x2 */ u16 unk_2; // MM3D's
    /* 0x4 */ u32 gpFlag2;
} SCmdRoomBehavior; // size = 0x8

typedef struct SCmdLightSettingList {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 num;
    /* 0x4 */ u32 offset;
} SCmdLightSettingList; // size = 0x8

typedef struct SCmdSkyboxSettings {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u8 unk_2; // MM3D's
    /* 0x3 */ u8 unk_3; // MM3D's
    /* 0x4 */ u8 skyboxId;
    /* 0x5 */ u8 skyboxConfig;
    /* 0x6 */ u8 envLightMode;
    /* 0x7 */ char unk_7[0x1];
} SCmdSkyboxSettings; // size = 0x8

typedef struct SCmdSkyboxDisables {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5;
    /* 0x6 */ u8 unk_6; // MM3D's
    /* 0x7 */ u8 unk_7; // MM3D's
} SCmdSkyboxDisables;   // size = 0x8

typedef struct SCmdSoundSettings {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 specId;
    /* 0x2 */ u8 ambienceId;
    /* 0x4 */ u32 seqId;
} SCmdSoundSettings; // size = 0x8

typedef struct SCmdEchoSettings {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u16 unk_2; // MM3D's
    /* 0x4 */ u16 unk_4; // MM3D's
    /* 0x6 */ u8 echo;
} SCmdEchoSettings; // size = 0x8

typedef struct SCmdCsScriptList {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 scriptListCount;
    /* 0x2 */ u16 flags;  // SCENE_CMD_FLAG_*
    /* 0x4 */ u32 offset; // to CsScriptEntry's
} SCmdCsScriptList;       // size = 0x8

typedef struct SCmdRegionVisited {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ char unk_2[0x6];
} SCmdRegionVisited; // size = 0x8

typedef struct MapDataScene {
    /* 0x0 */ void* rooms; // an offset until the command is relocated
} MapDataScene;

typedef struct SCmdMapData {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u16 flags;          // SCENE_CMD_FLAG_*
    /* 0x4 */ MapDataScene* data; // an offset until the command is relocated
} SCmdMapData;                    // size = 0x8

typedef struct SCmdColHeader {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u16 flags;                    // SCENE_CMD_FLAG_*
    /* 0x4 */ struct CollisionHeader* data; // an offset until the command is relocated
} SCmdColHeader;                            // size = 0x8

typedef union SceneCmd {
    /* any  */ SCmdBase base;
    /* 0x03 */ SCmdColHeader colHeader;
    /* 0x04 */ SCmdRoomList roomList;
    /* 0x05 */ SCmdWindSettings windSettings;
    /* 0x08 */ SCmdRoomBehavior roomBehavior;
    /* 0x0F */ SCmdLightSettingList lightSettingList;
    /* 0x11 */ SCmdSkyboxSettings skyboxSettings;
    /* 0x12 */ SCmdSkyboxDisables skyboxDisables;
    /* 0x15 */ SCmdSoundSettings soundSettings;
    /* 0x16 */ SCmdEchoSettings echoSettings;
    /* 0x17 */ SCmdCsScriptList scriptList;
    /* 0x19 */ SCmdRegionVisited regionVisited;
    /* 0x1C */ SCmdMapData mapData;
} SceneCmd; // size = 0x8

#ifdef __cplusplus
extern "C" {
#endif
s32 Scene_CommandSkyboxSettings(char* scene, struct PlayState* play, SceneCmd* cmd); // 0x4ECCB8
#ifdef __cplusplus
}
#endif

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

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/tables/scene_table.h: the scene numbers,
// which Play_GetOriginalSceneId confirms are MM3D's for the scenes it names.
typedef enum SceneId {
    /* 0x00 */ SCENE_20SICHITAI2,
    /* 0x01 */ SCENE_UNSET_01,
    /* 0x02 */ SCENE_UNSET_02,
    /* 0x03 */ SCENE_UNSET_03,
    /* 0x04 */ SCENE_UNSET_04,
    /* 0x05 */ SCENE_UNSET_05,
    /* 0x06 */ SCENE_UNSET_06,
    /* 0x07 */ SCENE_KAKUSIANA,
    /* 0x08 */ SCENE_SPOT00,
    /* 0x09 */ SCENE_UNSET_09,
    /* 0x0A */ SCENE_WITCH_SHOP,
    /* 0x0B */ SCENE_LAST_BS,
    /* 0x0C */ SCENE_HAKASHITA,
    /* 0x0D */ SCENE_AYASHIISHOP,
    /* 0x0E */ SCENE_UNSET_0E,
    /* 0x0F */ SCENE_UNSET_0F,
    /* 0x10 */ SCENE_OMOYA,
    /* 0x11 */ SCENE_BOWLING,
    /* 0x12 */ SCENE_SONCHONOIE,
    /* 0x13 */ SCENE_IKANA,
    /* 0x14 */ SCENE_KAIZOKU,
    /* 0x15 */ SCENE_MILK_BAR,
    /* 0x16 */ SCENE_INISIE_N,
    /* 0x17 */ SCENE_TAKARAYA,
    /* 0x18 */ SCENE_INISIE_R,
    /* 0x19 */ SCENE_OKUJOU,
    /* 0x1A */ SCENE_OPENINGDAN,
    /* 0x1B */ SCENE_MITURIN,
    /* 0x1C */ SCENE_13HUBUKINOMITI,
    /* 0x1D */ SCENE_CASTLE,
    /* 0x1E */ SCENE_DEKUTES,
    /* 0x1F */ SCENE_MITURIN_BS,
    /* 0x20 */ SCENE_SYATEKI_MIZU,
    /* 0x21 */ SCENE_HAKUGIN,
    /* 0x22 */ SCENE_ROMANYMAE,
    /* 0x23 */ SCENE_PIRATE,
    /* 0x24 */ SCENE_SYATEKI_MORI,
    /* 0x25 */ SCENE_SINKAI,
    /* 0x26 */ SCENE_YOUSEI_IZUMI,
    /* 0x27 */ SCENE_KINSTA1,
    /* 0x28 */ SCENE_KINDAN2,
    /* 0x29 */ SCENE_TENMON_DAI,
    /* 0x2A */ SCENE_LAST_DEKU,
    /* 0x2B */ SCENE_22DEKUCITY,
    /* 0x2C */ SCENE_KAJIYA,
    /* 0x2D */ SCENE_00KEIKOKU,
    /* 0x2E */ SCENE_POSTHOUSE,
    /* 0x2F */ SCENE_LABO,
    /* 0x30 */ SCENE_DANPEI2TEST,
    /* 0x31 */ SCENE_UNSET_31,
    /* 0x32 */ SCENE_16GORON_HOUSE,
    /* 0x33 */ SCENE_33ZORACITY,
    /* 0x34 */ SCENE_8ITEMSHOP,
    /* 0x35 */ SCENE_F01,
    /* 0x36 */ SCENE_INISIE_BS,
    /* 0x37 */ SCENE_30GYOSON,
    /* 0x38 */ SCENE_31MISAKI,
    /* 0x39 */ SCENE_TAKARAKUJI,
    /* 0x3A */ SCENE_UNSET_3A,
    /* 0x3B */ SCENE_TORIDE,
    /* 0x3C */ SCENE_FISHERMAN,
    /* 0x3D */ SCENE_GORONSHOP,
    /* 0x3E */ SCENE_DEKU_KING,
    /* 0x3F */ SCENE_LAST_GORON,
    /* 0x40 */ SCENE_24KEMONOMITI,
    /* 0x41 */ SCENE_F01_B,
    /* 0x42 */ SCENE_F01C,
    /* 0x43 */ SCENE_BOTI,
    /* 0x44 */ SCENE_HAKUGIN_BS,
    /* 0x45 */ SCENE_20SICHITAI,
    /* 0x46 */ SCENE_21MITURINMAE,
    /* 0x47 */ SCENE_LAST_ZORA,
    /* 0x48 */ SCENE_11GORONNOSATO2,
    /* 0x49 */ SCENE_SEA,
    /* 0x4A */ SCENE_35TAKI,
    /* 0x4B */ SCENE_REDEAD,
    /* 0x4C */ SCENE_BANDROOM,
    /* 0x4D */ SCENE_11GORONNOSATO,
    /* 0x4E */ SCENE_GORON_HAKA,
    /* 0x4F */ SCENE_SECOM,
    /* 0x50 */ SCENE_10YUKIYAMANOMURA,
    /* 0x51 */ SCENE_TOUGITES,
    /* 0x52 */ SCENE_DANPEI,
    /* 0x53 */ SCENE_IKANAMAE,
    /* 0x54 */ SCENE_DOUJOU,
    /* 0x55 */ SCENE_MUSICHOUSE,
    /* 0x56 */ SCENE_IKNINSIDE,
    /* 0x57 */ SCENE_MAP_SHOP,
    /* 0x58 */ SCENE_F40,
    /* 0x59 */ SCENE_F41,
    /* 0x5A */ SCENE_10YUKIYAMANOMURA2,
    /* 0x5B */ SCENE_14YUKIDAMANOMITI,
    /* 0x5C */ SCENE_12HAKUGINMAE,
    /* 0x5D */ SCENE_17SETUGEN,
    /* 0x5E */ SCENE_17SETUGEN2,
    /* 0x5F */ SCENE_SEA_BS,
    /* 0x60 */ SCENE_RANDOM,
    /* 0x61 */ SCENE_YADOYA,
    /* 0x62 */ SCENE_KONPEKI_ENT,
    /* 0x63 */ SCENE_INSIDETOWER,
    /* 0x64 */ SCENE_26SARUNOMORI,
    /* 0x65 */ SCENE_LOST_WOODS,
    /* 0x66 */ SCENE_LAST_LINK,
    /* 0x67 */ SCENE_SOUGEN,
    /* 0x68 */ SCENE_BOMYA,
    /* 0x69 */ SCENE_KYOJINNOMA,
    /* 0x6A */ SCENE_KOEPONARACE,
    /* 0x6B */ SCENE_GORONRACE,
    /* 0x6C */ SCENE_TOWN,
    /* 0x6D */ SCENE_ICHIBA,
    /* 0x6E */ SCENE_BACKTOWN,
    /* 0x6F */ SCENE_CLOCKTOWER,
    /* 0x70 */ SCENE_ALLEY,
    /* 0x71 */ SCENE_MAX
} SceneId;

#endif
