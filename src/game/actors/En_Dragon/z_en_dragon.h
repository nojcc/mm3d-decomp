// The Deep Python of Pinnacle Rock. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dragon/z_en_dragon.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DRAGON_H
#define MM3D_Z_EN_DRAGON_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDragon;

typedef void (*EnDragonActionFunc)(struct EnDragon*, PlayState*);

// mm's limb names; the values are the game's (FUN_003f924c).
#define DEEP_PYTHON_LIMB_HEAD_AND_COLLAR_ROOT 11
#define DEEP_PYTHON_LIMB_JAW 12
#define DEEP_PYTHON_LIMB_MAX 14

typedef struct EnDragon {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo; // MM3D's: the object's archive
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ SkelJoint jointTable[DEEP_PYTHON_LIMB_MAX];
    /* 0x560 */ SkelJoint morphTable[DEEP_PYTHON_LIMB_MAX];
    /* 0x838 */ EnDragonActionFunc actionFunc;
    /* 0x83C */ char unk_83C[0x4];
    /* 0x840 */ s32 pythonIndex;
    /* 0x844 */ Vec3f jawPos;
    /* 0x850 */ Vec3f burrowEntrancePos;
    /* 0x85C */ Vec3f playerGrabPosition;
    /* 0x868 */ char unk_868[0x24];
    /* 0x88C */ Vec3f focusPos;
    /* 0x898 */ char unk_898[0xC];
    /* 0x8A4 */ s16 timer;
    /* 0x8A6 */ char unk_8A6[0x2];
    /* 0x8A8 */ s16 hasGrabbedPlayer;
    /* 0x8AA */ s16 action;
    /* 0x8AC */ char unk_8AC[0x2];
    /* 0x8AE */ s16 state;
    /* 0x8B0 */ s16 grabCsId;
    /* 0x8B2 */ s16 deathCsId;
    /* 0x8B4 */ char unk_8B4[0x6];
    /* 0x8BA */ s16 grabTimer;
    /* 0x8BC */ char unk_8BC[0x4];
    /* 0x8C0 */ f32 scale;
    /* 0x8C4 */ char unk_8C4[0x4];
    /* 0x8C8 */ ColliderJntSph collider;
    /* 0x8E8 */ ColliderJntSphElement colliderElements[8];
} EnDragon;

// EnDragon.action, mm's DeepPythonAction.
#define DEEP_PYTHON_ACTION_IDLE 0
#define DEEP_PYTHON_ACTION_EXTEND 1
#define DEEP_PYTHON_ACTION_DEAD 6

#define EN_DRAGON_GET_PYTHON_INDEX(thisx) (((thisx)->params >> 7) & 0x1F)

void EnDragon_Init(Actor* thisx, PlayState* play);  // 0x3CD2D4
void FUN_0030bc30(EnDragon* self);                  // 0x30BC30, mm's EnDragon_SetupRetreatOrIdle
void FUN_0056d4a4(EnDragon* self, PlayState* play); // 0x56D4A4, mm's EnDragon_RetreatOrIdle
// 0x3F924C, mm's EnDragon_PostLimbDraw
void FUN_003f924c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);

#ifdef __cplusplus
}

void EnDragon_SpawnBubbles(EnDragon* self, PlayState* play, Vec3fArg basePos); // 0x241FFC
#endif

#endif
