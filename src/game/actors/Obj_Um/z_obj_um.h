// Cremia's cart. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Um/z_obj_um.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_UM_H
#define MM3D_Z_OBJ_UM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHorse;
struct ObjUm;

typedef void (*ObjUmActionFunc)(struct ObjUm*, PlayState*);

#define MILK_POTS_COUNT 3

typedef struct ObjUm {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjUmActionFunc actionFunc;
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ char unk_29C[0xB7C];
    /* 0xE18 */ s16 wheelRot;
    /* 0xE1A */ char unk_E1A[0xA];
    /* 0xE24 */ Actor* donkey; // mm's EnHorse*
    /* 0xE28 */ s32 pathIndex;
    /* 0xE2C */ s32 pointIndex;
    /* 0xE30 */ char unk_E30[0x30];
    /* 0xE60 */ s32 flags;
    /* 0xE64 */ char unk_E64[0xC];
    /* 0xE70 */ s32 animIndex;
    /* 0xE74 */ Vec3f unk_308; // mm's name, after its offset there; likewise below
    /* 0xE80 */ s32 potsLife[MILK_POTS_COUNT];
    /* 0xE8C */ char unk_E8C[0x38];
    /* 0xEC4 */ struct EnHorse* bandit1;
    /* 0xEC8 */ struct EnHorse* bandit2;
    /* 0xECC */ Vec3f unk_360[16];
    /* 0xF8C */ s32 unk_420;
    /* 0xF90 */ ColliderCylinder banditsCollisions[2];
    /* 0x1040 */ char unk_1040[0xC];
    /* 0x104C */ u16 lastTime;
    /* 0x1050 */ s32 unk_4CC;
    /* 0x1054 */ s32 eyeTexIndex;
    /* 0x1058 */ s32 mouthTexIndex;
    /* 0x105C */ char unk_105C[0x4];
    /* 0x1060 */ s32 unk_4DC;
    /* 0x1064 */ s32 areAllPotsBroken;
} ObjUm;

typedef enum ObjUmPathState {
    /* 0 */ OBJUM_PATH_STATE_0,
    /* 1 */ OBJUM_PATH_STATE_1,
    /* 2 */ OBJUM_PATH_STATE_FINISH,
    /* 3 */ OBJUM_PATH_STATE_3,
    /* 4 */ OBJUM_PATH_STATE_4
} ObjUmPathState;

#define OBJ_UM_ANIM_TROT 0
#define OBJ_UM_ANIM_GALLOP 1
#define OBJ_UM_ANIM_IDLE 2
#define OBJ_UM_ANIM_LOOK_BACK 4
#define OBJ_UM_ANIM_MINUS_1 -1

// object_um's animations, by index (MM3D's): mm's gUmGallopAnim, gUmLookBackAnim, gUmTrotAnim and gUmIdleAnim.
#define gUmGallopAnim ((struct AnimationHeader*)0)
#define gUmLookBackAnim ((struct AnimationHeader*)1)
#define gUmTrotAnim ((struct AnimationHeader*)2)
#define gUmIdleAnim ((struct AnimationHeader*)3)

#define OBJ_UM_FLAG_MOVING (1 << 1)
#define OBJ_UM_FLAG_0004 (1 << 2)
#define OBJ_UM_FLAG_WAITING (1 << 3)
#define OBJ_UM_FLAG_0010 (1 << 4)
#define OBJ_UM_FLAG_DRAWN_FLOOR (1 << 5)
#define OBJ_UM_FLAG_PLAYING_MINIGAME (1 << 7)
#define OBJ_UM_FLAG_LOOK_BACK (1 << 11)
#define OBJ_UM_FLAG_MINIGAME_FINISHED (1 << 13)
#define OBJ_UM_FLAG_4000 (1 << 14) // MM3D's: ObjUm_StartCs sets it

ObjUmPathState ObjUm_UpdatePath(ObjUm* self, PlayState* play);        // 0x3895EC
void ObjUm_SetPlayerPosition(ObjUm* self, PlayState* play);           // 0x260BBC
void ObjUm_ChangeAnim(ObjUm* self, PlayState* play, s32 animIndex);   // 0x5451E8
void func_80B7A0E0(ObjUm* self, PlayState* play);                     // 0x347070
void ObjUm_RunMinigame(ObjUm* self, PlayState* play);                 // 0x3DE368
void FUN_00549dac(ObjUm* self, PlayState* play);                      // 0x549DAC, mm's func_80B7A614
void func_80B7A7AC(ObjUm* self, PlayState* play);                     // 0x2F28FC
void func_80B7A860(ObjUm* self, PlayState* play);                     // 0x2A15F0
void ObjUm_PostMilkRunWaitPathFinished(ObjUm* self, PlayState* play); // 0x248944
void ObjUm_RanchStartCs(ObjUm* self, PlayState* play);                // 0x34712C
void func_80B7A070(ObjUm* self, PlayState* play);                     // 0x261140
void ObjUm_StartCs(ObjUm* self, PlayState* play);                     // 0x332084
void func_80B7AB78(ObjUm* self, PlayState* play);                     // 0x373B3C
void func_80B7ABE4(ObjUm* self, PlayState* play);                     // 0x24889C
void ObjUm_PostMilkRunStartCs(ObjUm* self, PlayState* play);          // 0x248A68

// mm's struct, with bytes for the first three
typedef struct ObjUmBanditData {
    /* 0x0 */ u8 unk_00;
    /* 0x1 */ u8 unk_04; // mm's names, after their offsets there
    /* 0x2 */ u8 unk_08;
    /* 0x4 */ f32 unk_0C;
    /* 0x8 */ s32 unk_10;
} ObjUmBanditData; // size = 0xC

extern ObjUmBanditData D_0068CC64[12];

s32 func_80B78A54(ObjUm* self, PlayState* play, s32 arg2, struct EnHorse* arg3, struct EnHorse* arg4); // 0x4C103C
s32 FUN_00247430(ObjUm* self, PlayState* play); // 0x247430, mm's func_80B78DF0
s32 FUN_00469694(ObjUm* self, struct EnHorse* bandit1, struct EnHorse* bandit2, PlayState* play); // 0x469694

#ifdef __cplusplus
}
#endif

#endif
