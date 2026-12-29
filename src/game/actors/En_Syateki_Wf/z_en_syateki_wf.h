// A Wolfos of the Swamp Shooting Gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Wf/z_en_syateki_wf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SYATEKI_WF_H
#define MM3D_Z_EN_SYATEKI_WF_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SG_WOLFOS_GET_INDEX(thisx) (((thisx)->params & 0xFF00) >> 8)

struct EnSyatekiWf;

typedef void (*EnSyatekiWfActionFunc)(struct EnSyatekiWf*, PlayState*);

typedef struct EnSyatekiWf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x888];
    /* 0xB0C */ FaceAnimations faceAnims;
    /* 0xCFC */ char unk_CFC[0x4];
    /* 0xD00 */ EnSyatekiWfActionFunc actionFunc;
    /* 0xD04 */ s16 isActive;
    /* 0xD06 */ s16 timer;
    /* 0xD08 */ s16 waitTimer;
    /* 0xD0C */ Vec3s* pathPoints;
    /* 0xD10 */ s16 currentPointIndex;
    /* 0xD12 */ char unk_D12[0xA];
    /* 0xD1C */ u8 eyeIndex;
} EnSyatekiWf;

#define SG_WOLFOS_ANIM_RUN 1
#define SG_WOLFOS_ANIM_LAND 3

extern AnimationInfo D_00684A0C[]; // mm's sAnimationInfo

void EnSyatekiWf_WaitForSignal(EnSyatekiWf* self, PlayState* play); // 0x347A2C
void EnSyatekiWf_Jump(EnSyatekiWf* self, PlayState* play);          // 0x3479E8
void EnSyatekiWf_Howl(EnSyatekiWf* self, PlayState* play);          // 0x347998
void EnSyatekiWf_Land(EnSyatekiWf* self, PlayState* play);          // 0x3EEDB4
void EnSyatekiWf_SetupRun(EnSyatekiWf* self);                       // 0x4B1248: inlined in z_en_syateki_wf.cpp
void EnSyatekiWf_WaitToMove(EnSyatekiWf* self, PlayState* play);    // 0x4B1294
void EnSyatekiWf_Run(EnSyatekiWf* self, PlayState* play);           // 0x3EEDE8
void EnSyatekiWf_Draw(Actor* thisx, PlayState* play);               // 0x4BC028
void EnSyatekiWf_Dead(EnSyatekiWf* self, PlayState* play);          // 0x347870
void FUN_0044ad30(EnSyatekiWf* self); // 0x44AD30, where mm calls EnSyatekiWf_SetupWaitForSignal

#ifdef __cplusplus
}
#endif

#endif
