// The game's globals, as far as decompiled code refers to them. Addresses are in
// symbols/data.csv.
#ifndef MM3D_VARIABLES_H
#define MM3D_VARIABLES_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

extern u32 D_006B09B0;           // 0x6B09B0: a service handle, closed by FUN_001cb5f4
extern char D_007C9088;          // 0x7C9088: a shared memory block, released by FUN_001cb5f4
extern const char* D_006A09A4[]; // 0x6A09A4: the save files' paths, save0.bin to save2.bin
extern Color_RGBA8 gWhiteColor;
extern Color_RGBA8 D_00657400; // 0x657400: { 255, 255, 200, 255 }
extern Vec3f gZeroVec3f;       // 0x0076F51C
extern Vec3s gZeroVec3s;       // 0x00656BA4
extern u16 sATan2Tbl[];        // sys_math_atan.c's arctangent table
// mm's sAnimationInfo of z_en_akindonuts.c; the Akindonuts, Sellnuts and Scopenuts code all read this one
// table.
extern AnimationInfoS sEnAkindonutsAnimationInfo[]; // 0x00682DB0
extern AnimationInfoS sEnTrtAnimationInfo[];        // 0x00686508, mm's sAnimationInfo of z_en_trt.c
extern AnimationInfoS sEnSGoroAnimationInfo[];      // 0x00684B68, mm's sAnimationInfo of z_en_s_goro.c
extern AnimationInfoS sEnFsnAnimationInfo[];        // 0x00675D88, mm's sAnimationInfo of z_en_fsn.c
extern s16 gDungeonBossWarpSceneId;                 // 0x006688AA, the boss room the player left by a blue warp

// A global object at 0x006A3A48 whose type is not known yet. The fields are the ones matched code reads or writes:
// FUN_001ccdb4 and FUN_00105e34 load and store the allocator at +0, and global_word_loads.cpp has a getter
// for each word after it. Its size is not known; the next symbol is at 0x006A3DD8.
typedef struct UnkData_006A3A48 {
    /* 0x00 */ struct Unk63BB04* unk_00; // the allocator
    /* 0x04 */ struct Unk1D6F7C* unk_04; // include/grezzo/class_0063ba7c.h
    /* 0x08 */ struct Unk140E10* unk_08; // include/grezzo/gpu_command_buffer.h
    /* 0x0C */ void* unk_0C;             // FUN_005e6aec stores a fill colour in it
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ void* unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ struct Unk1097F4* unk_20; // what makes the models (FUN_001f19e8)
    /* 0x24 */ u32 unk_24;
} UnkData_006A3A48;
extern UnkData_006A3A48 D_006A3A48;

// An entry of D_006890F4's table, 0x728 bytes. FUN_00177940 tests bit 2 of its first byte.
typedef struct UnkData_006890F4Entry {
    /* 0x000 */ u8 flags;
    /* 0x001 */ char unk_001[0x727];
} UnkData_006890F4Entry;

// An entry of D_006890F4's rooms (+0x4), 0xC bytes.
typedef struct UnkData_006890F4Room {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s16 unk_4;
    /* 0x6 */ char unk_6[0x6];
} UnkData_006890F4Room;

// An entry of D_006890F4's flags (+0x18), 8 bytes: bits that week event and switch flags set (FUN_004f6c30,
// FUN_00507a8c). What an entry stands for is not known.
typedef struct UnkData_006890F4Flags {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ char unk_5[0x3];
} UnkData_006890F4Flags; // size = 0x8

// What D_006890F4 points to at +0: the table of entries.
typedef struct UnkData_006890F4Table {
    /* 0x00 */ UnkData_006890F4Entry* entries;
    /* 0x04 */ u8 unk_04; // FUN_004fd700 tests it
    /* 0x05 */ char unk_05[0xB];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
} UnkData_006890F4Table;

// A global object at 0x006890F4 whose type is not known yet. The fields are the ones matched code reads or writes:
// FUN_00177940 indexes the table with index (+0x54), and global_byte_loads.cpp and global_signed_byte_loads.cpp have a
// getter or setter for each byte after it. Its size is not known.
typedef struct UnkData_006890F4 {
    /* 0x00 */ UnkData_006890F4Table* table;
    /* 0x04 */ struct UnkData_006890F4Room* rooms; // FUN_004e47dc stores a room's unk_4
    /* 0x08 */ u32 unk_08;                         // FUN_00486e2c sets it with unk_0E
    /* 0x0C */ u16 roomCount;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u32 unk_10; // FUN_00464950 sets bits in it and FUN_004a79cc clears them
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ struct UnkData_006890F4Flags* flags; // an array; 0x4BD5A8 allocates it
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20; // FUN_004f6b18's zoom, or unk_24
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ char unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34; // FUN_0051104c keeps the clamped position in it and unk_38
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C; // FUN_0018e9f0 stores a thirtieth of the way from unk_2C to unk_34 in it and unk_40
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44; // FUN_001e4388 sets it with unk_48 when asked
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u16 unk_4C; // FUN_004cde68 sets it with unk_4E
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ s8 index;
    /* 0x55 */ char unk_55[0x1];
    /* 0x56 */ s8 unk_56;
    /* 0x57 */ u8 unk_57; // FUN_001b2a54 clears it
    /* 0x58 */ s8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ s8 unk_5A;
    /* 0x5B */ char unk_5B[0x2];
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ s8 unk_5E;
} UnkData_006890F4;
extern UnkData_006890F4 D_006890F4;

extern u8 D_0079BBB9[8][2];
extern InitChainEntry D_0068B830[];
extern char D_0063CD48;                        // the vtable FUN_00109dd8 stores
extern s16 D_00669CE0[];                       // object ids, by an actor's parameters less 5 (FUN_003eaaec)
extern struct AnimationSpeedInfo D_00686024[]; // FUN_00490f24's animations
extern s32 D_00620F48[];                       // eight words, copied by the constructor at 0x5B4AEC
extern s32 D_00625050[];                       // sound ids, by an actor's parameters (FUN_004390e8)
extern char D_006A406C;
extern const f32 D_00632840[];
struct DistortionRequest;
extern struct DistortionRequest sDistortionRequest; // src/game/z_quake.cpp
extern s32* D_00678C74[];
extern u8 D_00678C98[];
extern u8 D_006251E8[];
extern f32 D_006251F4[];
extern u8 D_00625180[];
extern f32 D_0062518C[];
extern u8 D_006251BC[];
extern u8 D_00683DB0[];
extern f32 D_00683DBC[];
extern struct InitChainEntry D_006881CC[];
extern u8 D_006600A2[];
extern s8 D_00686E10[];
extern struct InitChainEntry D_006855B4[];
extern s8 D_00675D38[];
extern const u8 D_006205FE[];  // what the map screen asks for (FUN_005a1c1c), by index
extern const u16 D_006207FA[]; // the map screen's messages, by index
extern const u8 D_00625380[][4];
extern const s32 D_00622960[4][5]; // the item grid of a new game
// The index strips and texture coordinates func_0014E060 fills in for the effects.
extern u16 D_0066AC9C[120 * 6];
extern u16 D_0066B23C[30 * 6];
extern f32 D_00797B24[60 * 2 * 2];
extern f32 D_00797EE4[106 * 2 * 2];
extern u16 D_00798584[];
extern Vec3f D_00788800;

// The global object at 0x00687DDC, as far as matched code reads it.
struct Unk1F202C;

typedef struct UnkData_00687DDC {
    /* 0x00 */ class Unk79CEC0* unk_0;  // FUN_001807d8 and FUN_00146190 take it
    /* 0x04 */ struct Unk63C030* unk_4; // given back with FUN_001b6574
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ struct Unk1F202C* unk_C; // five of them
    /* 0x10 */ char unk_10[0x48];
    /* 0x58 */ char desc[0x1CC]; // the draw list's description (Unk79CEC0Desc)
} UnkData_00687DDC;

extern UnkData_00687DDC D_00687DDC;

// The sound FUN_0014db3c stops: it sets the byte once it has.
typedef struct UnkData_006A0DE4 {
    /* 0x0 */ u8 stopped;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ s32 id;
} UnkData_006A0DE4;

extern UnkData_006A0DE4 D_006A0DE4;
extern u32 D_006A0DEC[];
// One animation table's entry, as far as FUN_0035930c reads it.
typedef struct Unk67746C {
    /* 0x00 */ u16 animation;
    /* 0x02 */ char unk_02[0x16];
} Unk67746C; // size = 0x18
extern Unk67746C D_0067746C[];
typedef struct Unk689F98 {
    /* 0x0 */ CollisionCheckInfoInit2 info;
    /* 0xA */ DamageTable damageTable;
} Unk689F98;
extern Unk689F98 D_00689F98;
// The models and the animation FUN_004093c0 gives its actor, by its parameter; -1 for none.
typedef struct Unk68A768 {
    /* 0x0 */ s32 model1;
    /* 0x4 */ s32 model2;
    /* 0x8 */ s32 anim;
} Unk68A768; // size = 0xC
extern Unk68A768 D_0068A768[];

// An object FUN_00138954 clears a field of.
typedef struct Unk6688A0 {
    /* 0x00 */ u8 openingEntranceIndex; // mm's gOpeningEntranceIndex
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ u8 unk_02;
} Unk6688A0;

extern Unk6688A0 D_006688A0;

// The global object at 0x007881D8, as far as matched code reads it.
typedef struct UnkData_007881D8 {
    /* 0x000 */ char unk_000[0x63B];
    /* 0x63B */ u8 unk_63B;
    /* 0x63C */ char unk_63C[0xF0];
    /* 0x72C */ u32 unk_72C; // a sound that EnDoor's FUN_00576c58 plays once and clears
    /* 0x730 */ char unk_730[0x28];
    /* 0x758 */ u32 unk_758; // a sequence, set by FUN_0026991c
} UnkData_007881D8;

extern UnkData_007881D8 D_007881D8;

// An entry of the table at 0x0065694C, one for each row of the item screen's sixth column.
typedef struct UnkData_0065694C {
    /* 0x0 */ char unk_0[0x5];
    /* 0x5 */ u8 slot;
    /* 0x6 */ char unk_6[0x2];
} UnkData_0065694C; // size = 0x8

extern UnkData_0065694C D_0065694C[];
extern u16 D_006568D8[]; // 0x006568D8: by mask, masksGivenOnMoon's byte above its bit

// The three words at 0x006A0158, which FUN_00229128 and FUN_00238ff8 read through one address.
typedef struct UnkData_006A0158 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} UnkData_006A0158;

extern UnkData_006A0158 D_006A0158;
extern InitChainEntry D_0068805C[]; // FUN_0046451c's
extern u8 D_0067D6FC[2][3];
extern f32 D_0065DA68;
extern ItemChangeInfo sPlayerItemChangeInfo[PLAYER_ITEM_CHG_MAX]; // 0x68FAFC: mm's, with its 15 change frames

// The linear memory and the heap FUN_00105960 and FUN_00105a40 map (svcControlMemory).
typedef struct UnkData_006A403C {
    /* 0x0 */ void* linear; // NULL while its size is 0
    /* 0x4 */ u32 linearSize;
    /* 0x8 */ u32 heapSize;
} UnkData_006A403C;

extern UnkData_006A403C D_006A403C;

struct ThreadLocalStorage;

typedef struct UnkData_006A404C {
    /* 0x0 */ void* unk_0;                      // an object FUN_0012a0f4 calls through its vtable
    /* 0x4 */ struct ThreadLocalStorage* unk_4; // the thread local storage of the thread that called FUN_00108314
} UnkData_006A404C;

extern UnkData_006A404C D_006A404C;

typedef struct UnkData_006A40A8 {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ s8 unk_1;
} UnkData_006A40A8;

extern UnkData_006A40A8 D_006A40A8;

// The graphics service's state.
typedef struct UnkData_006B0818 {
    /* 0x00 */ s8 unk_00; // set while the service is open (FUN_00115024 closes it)
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ char unk_03[0x19];
    /* 0x1C */ void* unk_1C; // the object GX_RequestDma and GX_MemoryFill queue their commands in, at +0x58
} UnkData_006B0818;

extern UnkData_006B0818 D_006B0818;

// Six guards of src/game/unsorted/singletons_656b44.cpp's statics, then a pointer reached from the first one.
typedef struct UnkData_00656B44 {
    /* 0x00 */ u32 guards[6];
    /* 0x18 */ void* unk_18; // FUN_001dd0c4 returns it, or 0x72F5D0 when it is NULL
} UnkData_00656B44;

extern UnkData_00656B44 D_00656B44;

typedef struct UnkData_00656B8C {
    /* 0x0 */ u8 unk_0;
    /* 0x4 */ void* unk_4; // 0x14 bytes Game_Loop allocates while unk_0 is set
} UnkData_00656B8C;

extern UnkData_00656B8C D_00656B8C;

// The start of z_camera's .data. sGlobalCamDataSettingsPtr is its word at +0x8, sCameraSettings starts at +0x4C.
typedef struct UnkData_00667848 {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 unk_10; // 2 at first
} UnkData_00667848;

extern UnkData_00667848 D_00667848;

// The draw list and texture sampler of z_eff_ss_blast.cpp, then that file's other statics.
struct UnkListAndSampler {
    /* 0x0 */ class Unk79CEC0* list;
    /* 0x4 */ struct Unk1F202C* sampler;
    /* 0x8 */ float unk_8;      // -2000.0f in the game's image
    /* 0xC */ char desc[0x118]; // the list's Unk79CEC0Desc, as far as Unk79CEC0_Ctor2 copies it
};
extern struct UnkListAndSampler D_0066C584;
// What the makers of the effects' texture samplers use.
extern struct Unk1F202C* D_0066C468; // z_eff_spark.cpp's
extern const s32 D_0066BB4C[];       // the texture of each kind of trail (FUN_0050d164)
// Three loaders; FUN_0014ed64 makes the second and the third.
struct Unk66AB3C {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ struct Unk168600* unk_4;
    /* 0x8 */ struct Unk168050* unk_8;
};
extern struct Unk66AB3C D_0066AB3C;
extern s32 D_00668C90[];
extern s32 D_0067107C[];
extern u8 D_0067D5A0[];
extern const char D_0063E238[];
extern const char D_0063E294[];
extern const char D_00644348[];
extern const char D_006442EC[];
extern struct Color_RGBAf D_006243E0[];
extern s32 D_006244B0[];
extern u8 D_006825B0[];
extern s32 D_00684AB4[];
extern struct Color_RGBAf D_006246EC[];
extern const char D_0062205C[]; // "ikana_s03.jdb"
extern s32 D_00678C04[];
extern s32 D_00624480[];
extern const char D_0017EA50[];
extern uint32_t D_0061ED78[];
extern struct InitChainEntry D_0065DFFC[];
extern f32 D_006890CC;
extern s32 D_00622B08[];
extern const u8 D_006232A8[]; // 0x006232A8: the table FUN_004c8d28 reads
extern u8 D_00623FC4[];
extern s32 D_00624048[];
extern s32 D_00624068[];
extern u16 D_00683D94[];
extern struct InitChainEntry D_006862C0[];
extern struct ColliderCylinderInit D_006862C4;
extern struct InitChainEntry D_0065D2BC[];
extern struct InitChainEntry D_0065D998[];
extern u8 D_0068924C;
extern u8 D_006919C6[];
extern struct LightInfo D_0079C698;
extern struct LightInfo D_0079C6B0;
extern struct InitChainEntry D_0067A120[];
extern struct ColliderCylinderInit D_00679FC4;
extern struct InitChainEntry D_0067A108[];
extern struct ColliderCylinderInit D_00679FFC;
extern struct AnimationInfo D_0066A374[];

extern f32 DAT_00798a38[12]; // 0x798A38: the positions FUN_00476f8c gives its drawer
extern f32 DAT_00623e4c[8];  // 0x623E4C: four pairs of texture coordinates

extern s32 D_00686248[];
extern struct AnimationInfo D_006828BC[];
extern struct InitChainEntry D_00679008[];
extern struct ColliderSphereInit D_00689F28;
extern struct ColliderSphereInit D_00689F60;
extern struct InitChainEntry D_0065C308[];
extern struct InitChainEntry D_0065C32C[];
// mm's sInitChain and sQuadInit of Arrow_Fire (FUN_003f0a00)
extern InitChainEntry DAT_0065c274[];
extern ColliderQuadInit DAT_0065c298;
extern s32 D_0066BBDC[];
extern struct InitChainEntry D_0068A764[];
extern s16 D_0068977E[];
extern s32 D_0068979C[];
extern struct InitChainEntry D_0065CD9C[];
extern s16 D_0065E168;
extern struct InitChainEntry D_0068BDC0[];
extern struct InitChainEntry D_0065DAC0[];
extern struct CollisionCheckInfoInit D_0065DA6C;
extern struct ColliderCylinderInit D_0065DA74;
extern u32 D_006306F0;
extern u8 D_00630AB0;
extern u8 D_006A407D;
extern u32 D_006B08A8;
extern u32 D_006306D8;

// What FUN_001ada10 frees up to a number of.
typedef struct Unk79C518 {
    /* 0x00 */ u8 unk_00; // 0xFF: to be freed
    /* 0x01 */ char unk_01[0x1F];
} Unk79C518;                     // size = 0x20
extern Unk79C518 D_0079C518[12]; // 0x0079C518

// A color that FUN_0014ee5c fills a lane with.
typedef struct Unk79BBCCFill {
    /* 0x00 */ Color_RGBAf color;
    /* 0x10 */ char unk_10[0x4];
} Unk79BBCCFill; // size = 0x14

extern Unk79BBCCFill D_0079BBCC[2][8]; // 0x0079BBCC: sixteen made and destroyed together (0x6189D8)

// How many fills of each of D_0079BBCC's two lists are in use.
typedef struct Unk687C2C {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} Unk687C2C;

extern Unk687C2C D_00687C2C; // 0x00687C2C

union SceneCmd;
extern s32 (*D_00692758[32])(char* scene, struct PlayState* play, union SceneCmd* cmd); // 0x00692758: by its code
struct EnInvadepohEffect;
extern void (*D_00679F64[])(struct EnInvadepohEffect*); // 0x00679F64: by the type of the effect
typedef struct Unk6A3DC8Node {
    /* 0x0 */ void* object;
    /* 0x4 */ s32 kind;
    /* 0x8 */ u32 id;
    /* 0xC */ struct Unk6A3DC8Node* next;
} Unk6A3DC8Node; // size = 0x10
typedef struct Unk6A3DC8 {
    /* 0x000 */ void* current[4];
    /* 0x010 */ Unk6A3DC8Node* buckets[512]; // by the low 9 bits of the id, in order of id
    /* 0x810 */ char unk_810[0x18];
    /* 0x828 */ u32* unk_828[32];
} Unk6A3DC8;
extern Unk6A3DC8* D_006A3DC8;       // 0x006A3DC8: the live objects by id
extern s32 D_0064FB70[4];           // 0x0064FB70: the live models, and the lists that made them; [3]: single models
extern struct Unk76F924 D_0076F924; // 0x0076F924: the map's chests
extern InitChainEntry D_0068B62C[]; // 0x0068B62C
extern s32 D_0062549C[];            // 0x0062549C: model indexes by set of 12, -1 none (FUN_002c2270)
extern s32 D_00625254[];            // 0x00625254: eye frames (FUN_00482e58)
extern s32 D_00625264[];            // 0x00625264: eye frames for the Deku and human forms (FUN_00482e58)
extern const char D_00641830[];     // 0x00641830: a location string (FUN_001359b4)
extern char D_0072F7F0[];           // 0x0072F7F0: a heap (FUN_001359b4)
extern struct Unk63AF88 D_0072F8C4; // 0x0072F8C4: the sound system's heap
// The object at 0x656B64: FUN_0014E9D4 tests its first byte, and FUN_00103ED4 stores at +8 the request that reads
// rom:/layout/Joker.mfpj.
typedef struct Unk656B64 {
    /* 0x0 */ u8 unk_0;
    /* 0x4 */ struct Unk63BB04* unk_4;
    /* 0x8 */ struct Unk63A094* layoutRequest;
} Unk656B64;
extern Unk656B64 D_00656B64;              // 0x00656B64
extern Color_RGBA8 D_0068D5FC;            // 0x0068D5FC: the dust's color (FUN_00220374)
extern Vec3f D_007AE790;                  // 0x007AE790: the dust's acceleration (FUN_00220374)
extern const char D_005B0638[];           // 0x005B0638: "out_btn_map_anim", in FUN_005b05f4's literals (FUN_005acd34)
extern struct AnimationInfo D_00683330[]; // 0x00683330 (FUN_002e7fa8)
extern u16 D_006A3A1E;                    // 0x006A3A1E (FUN_005e6638 sets it)
extern u32 D_006A3A88;                    // 0x006A3A88 (FUN_001262e0)
extern void* D_006A3A84;                  // 0x006A3A84 (FUN_005e29d8)
extern u8 D_006A0140;                     // 0x006A0140: a letterbox size (FUN_00619704)
extern SceneCutsceneInfo sSceneCutsceneInfo;   // 0x00687B8C
extern CutsceneManager sCutsceneMgr;           // 0x00687C14
extern CutsceneEntry sGlobalCutsceneEntries[]; // 0x00687B94: the entries of ids 120 and up
extern u32 D_00656760;                         // 0x00656760: the event of a color conversion's end (FUN_001512fc)
extern u32 D_00656B9C;                         // 0x00656B9C: mm's sRandInt (src/game/qrand.cpp)
extern struct Unk128564* D_006A3DAC;           // 0x006A3DAC (FUN_00128564)
extern void* D_006A3F08;                       // 0x006A3F08 (FUN_005c6e80)
extern s8 D_006A4048;                          // 0x006A4048: set once FUN_0010827c has run
extern struct Unk136624* D_006A44E4;           // 0x006A44E4 (FUN_00136624)
extern struct Unk6A39EC {
    /* 0x0 */ void* unk_0; // FUN_00105e90 sets it
    /* 0x4 */ s32 unk_4;   // the command list being filled (Graph_RunBoundCmdlist)
} D_006A39EC;              // 0x006A39EC
extern struct Unk6A39F8 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void (*unk_08)(s32, void*); // FUN_001159fc calls it with unk_0C
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ s32 unk_10; // counts the calls with 0x400
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ s32 unk_1C;
} D_006A39F8;                                              // 0x006A39F8
extern OsCriticalSection D_007B377C;                       // 0x007B377C: a ring's lock (FUN_0016b5ac)
extern u32 D_006A0160;                                     // 0x006A0160
extern u32 D_006A4080;                                     // 0x006A4080: the color conversion service's handle
extern char D_007B2D30;                                    // 0x007B2D30
extern char D_007B2E14;                                    // 0x007B2E14
extern char D_007C2D58;                                    // 0x007C2D58
extern s32 D_0068E024[][PLAYER_ANIMTYPE_MAX];              // 0x0068E024
extern u8 D_00691A44[];                                    // mm's D_801BFF90: the boots of each form
extern u8 D_00691BD4[];                                    // where mm has sActionModelGroups
extern PlayerModelIndices gPlayerModelTypes[];             // 0x00691C29
extern u8 sMaskItemIds[PLAYER_MASK_MAX - 1];               // 0x006921E0: mm's, the item of each mask
extern Vec3f D_00691FA4[3];                                // 0x00691FA4: the melee weapon's points; mm's D_801C0994
extern Vec3f D_00691FC8[3];                                // 0x00691FC8: a Goron's and Kafei's; mm's D_801C09B8
extern Vec3f D_00691FEC[3];                                // 0x00691FEC: MM3D's, with the Giant's Mask
extern EnvHazardTextTriggerEntry sEnvHazardTextTriggers[]; // 0x006921F8: mm's, by PLAYER_ENV_HAZARD_* - 1
// mm's sItemActionUpdateFuncs, by Player.heldItemAction.
extern PlayerUpperActionFunc D_0068F854[]; // 0x0068F854
extern s32 D_0068F20C[];                   // 0x0068F20C: an animation index for each player form
extern u32 sArrowDmgFlags[9];              // 0x006576E0
extern CutsceneCamera* sCurCsCamera;       // 0x00656B88
extern u8 sWaitingCutsceneList[16];        // 0x0079BBA8
extern const u8 DAT_00620760[];            // 0x00620760: each entrance scene's region (FUN_00595e70)
extern const s32 DAT_00620c38[];           // 0x00620C38: the regions of the fairy fountain's spawns, by curSpawn % 5

typedef f32 (*Unk7C45E0Func)(f32);
extern Unk7C45E0Func D_007C45E0[128]; // 0x7C45E0: the curve functions, by number (FUN_001c6830)
extern u8 D_00685A50;

extern f32 D_00623938[8]; // 0x00623938: four pairs of texture coordinates

#ifdef __cplusplus
}
#endif

#endif
