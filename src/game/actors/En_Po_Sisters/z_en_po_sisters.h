// The Poe Sisters. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.h, as far as the functions that include it read it.
#ifndef MM3D_Z_EN_PO_SISTERS_H
#define MM3D_Z_EN_PO_SISTERS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoSisters;

typedef void (*EnPoSistersActionFunc)(struct EnPoSisters*, PlayState*);

typedef struct EnPoSisters {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnPoSistersActionFunc actionFunc;
    /* 0x288 */ u8 unk_288; // FUN_00379554 tests it against 0, where mm tests type
    /* 0x289 */ s8 megCloneId;
    /* 0x28A */ char unk_28A[0x1];
    /* 0x28B */ u8 zTargetTimer;
    /* 0x28C */ char unk_28C[0x1];
    /* 0x28D */ u8 poSisterFlags;
    /* 0x28E */ union { // mm's union of the state timers
        s16 idleFlyingAnimationCounter;
        s16 spinInvisibleTimer;
        s16 megSurroundTimer;
        s16 fleeTimer;
        s16 spinTimer;
        s16 spinupTimer;
        s16 deathTimer;
    };
    /* 0x290 */ union {
        s16 invisibleTimer;
        s16 megClonesRemaining;
    };
    /* 0x292 */ char unk_292[0x752];
    /* 0x9E4 */ Color_RGBA8 color;
    /* 0x9E8 */ char unk_9E8[0xC0];
    /* 0xAA8 */ f32 megDistToPlayer;
    /* 0xAAC */ char unk_AAC[0x8];
    /* 0xAB4 */ LightNode* lightNode;
    /* 0xAB8 */ LightInfo lightInfo;
    /* 0xAD0 */ ColliderCylinder collider;
    /* 0xB28 */ char unk_B28[0x30];
    /* 0xB58 */ void* model;                  // MM3D's
    /* 0xB5C */ struct ModelPair* unk_B5C[8]; // MM3D's
    /* 0xB7C */ char unk_B7C[0x4];
} EnPoSisters; // size = 0xB80, the profile's

// From mm's z_en_po_sisters.h.
#define POE_SISTERS_MEG_REAL 0
#define POE_SISTERS_MEG_CLONE2 2

// From mm's z_en_po_sisters.c.
#define POE_SISTERS_FLAG_CHECK_AC (1 << 0)
#define POE_SISTERS_FLAG_UPDATE_SHAPE_ROT (1 << 1)
#define POE_SISTERS_FLAG_CHECK_Z_TARGET (1 << 2)
#define POE_SISTERS_FLAG_UPDATE_BGCHECK_INFO (1 << 4)
#define POE_SISTERS_FLAG_MATCH_PLAYER_HEIGHT (1 << 3)

void FUN_0033a124(EnPoSisters* self, PlayState* play);                        // 0x33A124: mm's MegSurroundPlayer
void FUN_0024c268(EnPoSisters* self, PlayState* play);                        // 0x24C268: mm's AttackConnectDrift
void FUN_00275684(EnPoSisters* self, PlayState* play);                        // 0x275684: mm's SpinAttack
void FUN_00379a28(EnPoSisters* self);                                         // 0x379A28: mm's SetupSpinAttack
void FUN_002c315c(EnPoSisters* self);                                         // 0x2C315C: mm's SetupAimlessIdleFlying
void FUN_00252660(EnPoSisters* self, PlayState* play);                        // 0x252660: mm's SpinUp
void FUN_00379554(EnPoSisters* self, PlayState* play);                        // 0x379554: mm's SetupSpinBackToVisible
void EnPoSisters_PoeSpawn(EnPoSisters* self, PlayState* play);                // 0x2540A4
void FUN_00414658(EnPoSisters* self, PlayState* play);                        // 0x414658: mm's MegCloneVanish
void FUN_0027c49c(EnPoSisters* self, PlayState* play);                        // 0x27C49C: mm's Flee
void FUN_00555bd4(EnPoSisters* self, PlayState* play);                        // 0x555BD4: mm's DeathStage1
void EnPoSisters_SpinToInvis(EnPoSisters* self, PlayState* play);             // 0x2FA38C
void EnPoSisters_MegCloneWaitForSpinBack(EnPoSisters* self, PlayState* play); // 0x3031E8
void EnPoSisters_AimlessIdleFlying2(EnPoSisters* self, PlayState* play);      // 0x570D80
void EnPoSisters_Destroy(Actor* thisx, PlayState* play);                      // 0x4811EC

#ifdef __cplusplus
}
#endif

#endif
