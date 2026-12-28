// A Guay of the Swamp Shooting Gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Crow/z_en_syateki_crow.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SYATEKI_CROW_H
#define MM3D_Z_EN_SYATEKI_CROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SG_GUAY_LIMB_COUNT 8

struct EnSyatekiCrow;

typedef void (*EnSyatekiCrowActionFunc)(struct EnSyatekiCrow*, PlayState*);

typedef struct EnSyatekiCrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x30];
    /* 0x228 */ SkelAnime skelAnime;
    /* 0x2B4 */ void (*actionFunc)(struct EnSyatekiCrow*, PlayState*);
    /* 0x2B8 */ s16 waitTimer;
    /* 0x2BA */ s16 pitchTarget;
    /* 0x2BC */ s16 yawTarget;
    /* 0x2BE */ s16 isActive;
    /* 0x2C0 */ s16 deathTimer;
    /* 0x2C4 */ Vec3s* pathPoints;
    /* 0x2C8 */ s16 currentPointIndex;
    /* 0x2CA */ s16 maxPointIndex;
    /* 0x2CC */ SkelJoint jointTable[SG_GUAY_LIMB_COUNT];
    /* 0x46C */ SkelJoint morphTable[SG_GUAY_LIMB_COUNT];
    /* 0x60C */ ColliderJntSph collider;
    /* 0x62C */ ColliderJntSphElement colliderElements[1];
} EnSyatekiCrow;

#define SG_GUAY_GET_INDEX(thisx) (((thisx)->params & 0xFF00) >> 8)
#define SG_GUAY_GET_WAIT_MOD(thisx) ((thisx)->params & 0xF)
#define SG_GUAY_GET_SPEED_MOD(thisx) (((thisx)->params & 0xF0) >> 4)

extern InitChainEntry sEnSyatekiCrowInitChain[];    // 0x006843B0, mm's sInitChain
extern ColliderJntSphInit sEnSyatekiCrowJntSphInit; // 0x006843A0, mm's sJntSphInit

#define NA_SE_EN_KAICHO_CRY 0x100051E

void EnSyatekiCrow_SetupWaitForSignal(EnSyatekiCrow* self);                    // 0x4945E0
void EnSyatekiCrow_Init(Actor* thisx, PlayState* play2);                       // 0x4BBE48
void EnSyatekiCrow_Fly(EnSyatekiCrow* self, PlayState* play);                  // 0x44AB58
void EnSyatekiCrow_Draw(Actor* thisx, PlayState* play);                        // 0x4DADD0
void EnSyatekiCrow_WaitToMove(struct EnSyatekiCrow* self, PlayState* play);    // 0x4D40F4
void EnSyatekiCrow_WaitForSignal(struct EnSyatekiCrow* self, PlayState* play); // 0x3C2BF0
void FUN_004bc000(Actor* thisx, PlayState* play);                              // 0x4BC000, mm's EnSyatekiCrow_Destroy

#ifdef __cplusplus
}
#endif

#endif
