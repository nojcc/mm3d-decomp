// The aliens' night cutscene actors (aliens, Romani, cows, UFO). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Invadepoh_Demo/z_en_invadepoh_demo.h, as far as it is used.
#ifndef MM3D_Z_EN_INVADEPOH_DEMO_H
#define MM3D_Z_EN_INVADEPOH_DEMO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnInvadepohDemo;

typedef void (*EnInvadepohDemoActionFunc)(struct EnInvadepohDemo*, PlayState*);
// The per-type init, destroy, cue and draw tables' functions (mm's EnInvadepohDemoFunc).
typedef void (*EnInvadepohDemoFunc)(struct EnInvadepohDemo*, PlayState*);

typedef enum EnInvadepohDemoType {
    /* 0 */ EN_INVADEPOH_DEMO_TYPE_ALIEN,
    /* 1 */ EN_INVADEPOH_DEMO_TYPE_ROMANI,
    /* 2 */ EN_INVADEPOH_DEMO_TYPE_COW,
    /* 3 */ EN_INVADEPOH_DEMO_TYPE_UFO,
    /* 4 */ EN_INVADEPOH_DEMO_TYPE_COW_TAIL,
    /* 5 */ EN_INVADEPOH_DEMO_TYPE_MAX
} EnInvadepohDemoType;

#define EN_INVADEPOH_DEMO_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define EN_INVADEPOH_DEMO_GET_CUEID_OFFSET(thisx) (((thisx)->params >> 11) & 0x7)
#define EN_INVADEPOH_DEMO_GET_PATH_INDEX(thisx) (((thisx)->params >> 4) & 0x7F)
#define EN_INVADEPOH_DEMO_GET_SPEED(thisx) ((thisx)->shape.rot.z)

#define ACTOR_EN_INVADEPOH_DEMO 0x229
#define GAMEPLAY_KEEP 0x1
#define OBJECT_MA1 0xB7
#define OBJECT_COW 0x146
#define WEEKEVENTREG_89_10 PACK_WEEKEVENTREG_FLAG(89, 0x10) // MM3D's: set as the UFO's cutscene reaches frame 1377

// MM3D's: the animation player of a model (the model's +0x98), as EnInvadepohDemo_Ufo_Init drives it.
struct EnInvadepohDemoAnimPlayer;
typedef struct EnInvadepohDemoAnimPlayerVtbl {
    /* 0x00 */ void* unk_00[4];
    /* 0x10 */ void (*setAnimation)(struct EnInvadepohDemoAnimPlayer* player, void* animation);
    /* 0x14 */ void* unk_14[2];
    /* 0x1C */ void (*setSpeed)(struct EnInvadepohDemoAnimPlayer* player, f32 speed);
    /* 0x20 */ void (*setLoop)(struct EnInvadepohDemoAnimPlayer* player, s32 loop);
} EnInvadepohDemoAnimPlayerVtbl;
typedef struct EnInvadepohDemoAnimPlayer {
    /* 0x00 */ EnInvadepohDemoAnimPlayerVtbl* vtbl;
} EnInvadepohDemoAnimPlayer;
typedef struct EnInvadepohDemoModel {
    /* 0x00 */ char unk_00[0x98];
    /* 0x98 */ EnInvadepohDemoAnimPlayer* animPlayer;
} EnInvadepohDemoModel;

typedef enum EnInvadepohDemoAlienCueId {
    /* 0 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_DO_NOTHING,
    /* 1 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_IDLE,
    /* 2 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_1,
    /* 3 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_2,
    /* 4 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_3,
    /* 5 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_4,
    /* 6 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_5,
    /* 7 */ EN_INVADEPOH_DEMO_ALIEN_CUEID_MAX
} EnInvadepohDemoAlienCueId;

typedef enum EnInvadepohDemoRomaniCueId {
    /* 0 */ EN_INVADEPOH_DEMO_ROMANI_CUEID_DO_NOTHING,
    /* 1 */ EN_INVADEPOH_DEMO_ROMANI_CUEID_IDLE,
    /* 2 */ EN_INVADEPOH_DEMO_ROMANI_CUEID_FOLLOW_PATH,
    /* 3 */ EN_INVADEPOH_DEMO_ROMANI_CUEID_MAX
} EnInvadepohDemoRomaniCueId;

typedef enum EnInvadepohDemoUfoCueId {
    /* 0 */ EN_INVADEPOH_DEMO_UFO_CUEID_DO_NOTHING,
    /* 1 */ EN_INVADEPOH_DEMO_UFO_CUEID_IDLE_1,
    /* 2 */ EN_INVADEPOH_DEMO_UFO_CUEID_FOLLOW_PATH,
    /* 3 */ EN_INVADEPOH_DEMO_UFO_CUEID_IDLE_2,
    /* 4 */ EN_INVADEPOH_DEMO_UFO_CUEID_KILL, // MM3D's
    /* 5 */ EN_INVADEPOH_DEMO_UFO_CUEID_MAX
} EnInvadepohDemoUfoCueId;

typedef enum EnInvadepohDemoCowCueId {
    /* 0 */ EN_INVADEPOH_DEMO_COW_CUEID_DO_NOTHING,
    /* 1 */ EN_INVADEPOH_DEMO_COW_CUEID_IDLE,
    /* 2 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1,
    /* 3 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_2,
    /* 4 */ EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_3,
    /* 5 */ EN_INVADEPOH_DEMO_COW_CUEID_MAX
} EnInvadepohDemoCowCueId;

typedef struct EnInvadepohDemo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnInvadepohDemoActionFunc actionFunc;
    /* 0x1FC */ s32 type;
    /* 0x200 */ f32 speed;
    /* 0x204 */ s32 cueChannel;
    /* 0x208 */ s32 cueId;
    /* 0x20C */ s32 pathIndex;
    /* 0x210 */ s32 pointIndex;
    /* 0x214 */ s32 objectSlot;
    /* 0x218 */ s32 drawFlags; // only DRAW_FLAG_SHOULD_DRAW
    /* 0x21C */ s32 cueIdOffset;
    /* 0x220 */ char unk_220[0x4];
    /* 0x224 */ SkelAnime skelAnime;
    /* 0x2AC */ char unk_2AC[0xC1C];
    /* 0xEC8 */ s16 ufoRotZ;
    /* 0xECC */ EnInvadepohDemoModel* model; // MM3D's: the UFO's flash
    /* 0xED0 */ char unk_ED0[0x10];
} EnInvadepohDemo; // size = 0xEE0

void EnInvadepohDemo_Cow_UpdateCommon(EnInvadepohDemo* self, PlayState* play);    // 0x248398
void EnInvadepohDemo_Cow_FollowPath(EnInvadepohDemo* self, PlayState* play);      // 0x531054
void EnInvadepohDemo_Ufo_FollowPath(EnInvadepohDemo* self, PlayState* play);      // 0x2B1564
void EnInvadepohDemo_Alien_WaitForObject(EnInvadepohDemo* self, PlayState* play); // 0x2F2AA8
// mm's EnInvadepohDemo_Alien_FollowPath and EnInvadepohDemo_Romani_FollowPath, which have the same code.
void FUN_0033060c(EnInvadepohDemo* self, PlayState* play);                          // 0x33060C
void FUN_00529e58(EnInvadepohDemo* self, PlayState* play);                          // 0x529E58
void EnInvadepohDemo_Init(Actor* thisx, PlayState* play);                           // 0x4D9CD8
void FUN_004d9d98(Actor* thisx, PlayState* play);                                   // 0x4D9D98
void EnInvadepohDemo_Draw(Actor* thisx, PlayState* play);                           // 0x4EA67C
void EnInvadepohDemo_Alien_Init(EnInvadepohDemo* self, PlayState* play);            // 0x530318
void EnInvadepohDemo_Romani_Init(EnInvadepohDemo* self, PlayState* play);           // 0x592328
void EnInvadepohDemo_Cow_Init(EnInvadepohDemo* self, PlayState* play);              // 0x518314
void EnInvadepohDemo_Ufo_Init(EnInvadepohDemo* self, PlayState* play);              // 0x519ED4
void EnInvadepohDemo_CowTail_Init(EnInvadepohDemo* self, PlayState* play);          // 0x26C09C
void EnInvadepohDemo_Cow_Destroy(EnInvadepohDemo* self, PlayState* play);           // 0x5183B4
void EnInvadepohDemo_CowTail_Destroy(EnInvadepohDemo* self, PlayState* play);       // 0x26C0F0
void EnInvadepohDemo_Alien_Idle(EnInvadepohDemo* self, PlayState* play);            // 0x4CFAA8
void EnInvadepohDemo_Romani_Idle(EnInvadepohDemo* self, PlayState* play);           // 0x529EEC
void EnInvadepohDemo_Cow_Idle(EnInvadepohDemo* self, PlayState* play);              // 0x248394
void EnInvadepohDemo_Ufo_Idle(EnInvadepohDemo* self, PlayState* play);              // 0x52A22C
void EnInvadepohDemo_SelectCueAction(EnInvadepohDemo* self, PlayState* play);       // 0x54A054
void EnInvadepohDemo_Romani_WaitForObject(EnInvadepohDemo* self, PlayState* play);  // 0x332C7C
void EnInvadepohDemo_Cow_WaitForObject(EnInvadepohDemo* self, PlayState* play);     // 0x2A1F08
void EnInvadepohDemo_CowTail_WaitForObject(EnInvadepohDemo* self, PlayState* play); // 0x3B7B20
void EnInvadepohDemo_Alien_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* limbMtx);  // 0x4DF3CC
// The unported functions of the per-type tables: an empty function (mm's EnInvadepohDemo_DoNothing), MM3D's
// per-type destroys of the alien (0x530378), Romani (0x592378) and the UFO (0x538EA4), the UFO's MM3D-only cue 4
// (0x5925EC, Actor_Kill), and the draws of the alien (0x247C94), Romani (0x529E2C), cow (0x531028), UFO (0x54591C)
// and cow tail (0x2BE454).
void FUN_00249bb8(EnInvadepohDemo* self, PlayState* play); // 0x249BB8
void FUN_00530378(EnInvadepohDemo* self, PlayState* play); // 0x530378
void FUN_00592378(EnInvadepohDemo* self, PlayState* play); // 0x592378
void FUN_00538ea4(EnInvadepohDemo* self, PlayState* play); // 0x538EA4
void FUN_005925ec(EnInvadepohDemo* self, PlayState* play); // 0x5925EC
void FUN_00247c94(EnInvadepohDemo* self, PlayState* play); // 0x247C94
void FUN_00529e2c(EnInvadepohDemo* self, PlayState* play); // 0x529E2C
void FUN_00531028(EnInvadepohDemo* self, PlayState* play); // 0x531028
void FUN_0054591c(EnInvadepohDemo* self, PlayState* play); // 0x54591C
void FUN_002be454(EnInvadepohDemo* self, PlayState* play); // 0x2BE454

#ifdef __cplusplus
}
#endif

#endif
