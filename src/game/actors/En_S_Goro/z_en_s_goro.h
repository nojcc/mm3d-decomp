// The Goron Shrine's Gorons and the Goron Village bomb shop's. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_S_Goro/z_en_s_goro.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_S_GORO_H
#define MM3D_Z_EN_S_GORO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSGoro;

typedef void (*EnSGoroActionFunc)(struct EnSGoro*, PlayState*);

#define GORON_LIMB_MAX 19 // MM3D's

typedef struct EnSGoro {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Actor* otherGoron;
    /* 0x1FC */ struct Model* model; // func_003B9C2C
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char faceAnims[0x1F0];
    /* 0x47C */ EnSGoroActionFunc actionFunc;
    /* 0x480 */ ColliderCylinder collider;
    /* 0x4D8 */ u16 actionFlags;
    /* 0x4DA */ char unk_4DA[0xE];
    /* 0x4E8 */ s16 eyeTexIndex;
    /* 0x4EA */ char unk_4EA[0x6];
    /* 0x4F0 */ s32 objectSlot;
    /* 0x4F4 */ SkelJoint jointTable[19];
    /* 0x8D0 */ SkelJoint morphTable[19];
    /* 0xCAC */ char unk_CAC[0x4];
    /* 0xCB0 */ s16 unk_CB0;
    /* 0xCB2 */ char unk_CB2[0x26];
    /* 0xCD8 */ u16 textId;
    /* 0xCDA */ s16 snorePhase;
    /* 0xCDC */ s32 animIndex;
    /* 0xCE0 */ s16 powderKegPrice;
} EnSGoro;

#define EN_S_GORO_GET_MAIN_TYPE(thisx) ((thisx)->params & 0xF)

#define EN_S_GORO_ACTIONFLAG_EYESOPEN (1 << 2)
#define EN_S_GORO_ACTIONFLAG_EARSCOVERED (1 << 3)
#define EN_S_GORO_ACTIONFLAG_ENGAGED (1 << 4)
#define EN_S_GORO_ACTIONFLAG_LASTMESSAGE (1 << 5)
#define EN_S_GORO_ACTIONFLAG_GKQUIET_ACKNOWLEDGED (1 << 6)
#define EN_S_GORO_ACTIONFLAG_SNOREPHASE (1 << 7)
#define EN_S_GORO_ACTIONFLAG_SUPPRESS_SNORE (1 << 11)

#define EN_S_GORO_ANIM_ROLLUP 4
#define EN_S_GORO_EYETEX_OPEN 0

void EnSGoro_ShopGoron_Talk(EnSGoro* self, PlayState* play);         // 0x29ADF0
u16 EnSGoro_ShrineGoron_NextTextId(EnSGoro* self, PlayState* play);  // 0x4688F0
void EnSGoro_SpringShrineGoron_Idle(EnSGoro* self, PlayState* play); // 0x29B14C
void EnSGoro_WinterShrineGoron_Idle(EnSGoro* self, PlayState* play); // 0x26A0A0
void EnSGoro_WinterShrineGoron_Talk(EnSGoro* self, PlayState* play); // 0x269FF8
void EnSGoro_Sleep(EnSGoro* self, PlayState* play);                  // 0x29ACD4
void EnSGoro_ShopGoron_FinishTransaction(EnSGoro* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
