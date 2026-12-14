// The bubble holding a Stray Fairy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Elfbub/z_en_elfbub.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ELFBUB_H
#define MM3D_Z_EN_ELFBUB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnElfbub;

typedef void (*EnElfbubActionFunc)(struct EnElfbub*, PlayState*);

#define ENELFBUB_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

// From mm's z_en_elforg.h.
#define STRAY_FAIRY_PARAMS(flag, nonDungeonArea, type) \
    ((((flag) & 0x7F) << 9) | (((nonDungeonArea) & 7) << 6) | ((type) & 0xF))
#define STRAY_FAIRY_AREA_CLOCK_TOWN 0
#define STRAY_FAIRY_TYPE_BUBBLE 2

typedef struct EnElfbub {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ s16 zRot;
    /* 0x252 */ s16 zRotDelta;
    /* 0x254 */ s16 oscillationAngle;
    /* 0x256 */ s16 popTimer;
    /* 0x258 */ f32 xScale;
    /* 0x25C */ char unk_25C[0x4];
    /* 0x260 */ EnElfbubActionFunc actionFunc;
    /* 0x264 */ void* model; // MM3D's
} EnElfbub;

extern ColliderCylinderInit sEnElfbubCylinderInit; // 0x00675638, mm's sCylinderInit

void EnElfbub_Init(Actor* thisx, PlayState* play);   // 0x3CD554
void EnElfbub_Update(Actor* thisx, PlayState* play); // 0x424CA0
void EnElfbub_Idle(EnElfbub* self, PlayState* play); // 0x58B8CC
void EnElfbub_Pop(EnElfbub* self, PlayState* play);  // 0x30EA88

#ifdef __cplusplus
}
#endif

#endif
