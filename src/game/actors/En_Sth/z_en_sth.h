// A Swamp Spider House or Oceanside Spider House man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sth/z_en_sth.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_STH_H
#define MM3D_Z_EN_STH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSth;

typedef void (*EnSthActionFunc)(struct EnSth*, PlayState*);

typedef struct EnSth {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x68A];
    /* 0x966 */ s16 animIndex;
    /* 0x968 */ u16 sthFlags;
    /* 0x96A */ u8 mainObjectSlot;
    /* 0x96B */ char unk_96B[0x1];
    /* 0x96C */ EnSthActionFunc actionFunc;
} EnSth;

#define STH_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define STH_GET_SWAMP_BODY(thisx) ((thisx)->params & 0x100)

#define STH_FLAG_DRAW_MASK_OF_TRUTH (1 << 0)
#define STH_FLAG_OCEANSIDE_SPIDER_HOUSE_GREET (1 << 1)
#define STH_FLAG_DISABLE_HEAD_TRACK (1 << 3)

#define STH_ANIM_MAX 8

#define SPIDER_HOUSE_TOKENS_REQUIRED 30

extern u16 sSthOceanspiderhousePanicText[];     // 0x00683CC4
extern ColliderCylinderInit sEnSthCylinderInit; // 0x00683CD8, mm's sCylinderInit

void EnSth_HandlePanicConversation(EnSth* self, PlayState* play);  // 0x3BEE88
void EnSth_DefaultIdle(EnSth* self, PlayState* play);              // 0x58909C
void EnSth_SwampSpiderHouseIdle(EnSth* self, PlayState* play);     // 0x30F744
void EnSth_MoonLookingIdle(EnSth* self, PlayState* play);          // 0x57C4F8
void EnSth_OceansideSpiderHouseIdle(EnSth* self, PlayState* play); // 0x2ABF18

#ifdef __cplusplus
}
#endif

#endif
