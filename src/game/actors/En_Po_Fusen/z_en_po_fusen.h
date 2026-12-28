// The Poe balloon Romani shoots at the ranch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Po_Fusen/z_en_po_fusen.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PO_FUSEN_H
#define MM3D_Z_EN_PO_FUSEN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoFusen;

typedef void (*EnPoFusenActionFunc)(struct EnPoFusen*, PlayState*);

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_POP 2

typedef struct EnPoFusen {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ EnPoFusenActionFunc actionFunc;
    /* 0x28C */ ColliderSphere collider;
    /* 0x2F4 */ char unk_2F4[0x3A8];
    /* 0x69C */ s16 randScaleChange;
    /* 0x69E */ s16 randXZRotChange;
    /* 0x6A0 */ s16 randYRotChange;
    /* 0x6A2 */ s16 avgBaseRotation;
    /* 0x6A4 */ s16 limbRotYRightUpperArm;
    /* 0x6A6 */ s16 limb46Rot;
    /* 0x6A8 */ s16 limb57Rot;
    /* 0x6AA */ s16 limbRotLeftHand;
    /* 0x6AC */ s16 limbRotChainAndLantern;
    /* 0x6AE */ s16 randBaseRotChange;
    /* 0x6B0 */ s16 fuse;
} EnPoFusen;

void EnPoFusen_Pop(EnPoFusen* self, PlayState* play);      // 0x36473C
void EnPoFusen_Idle(EnPoFusen* self, PlayState* play);     // 0x3647C4
void EnPoFusen_IdleFuse(EnPoFusen* self, PlayState* play); // 0x45CDC4
void FUN_00430588(Actor* thisx, PlayState* play);          // 0x430588, mm's EnPoFusen_Destroy

#ifdef __cplusplus
}
#endif

#endif
