// The rupees of the Deku Scrub playground. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gamelupy/z_en_gamelupy.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GAMELUPY_H
#define MM3D_Z_EN_GAMELUPY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGamelupy;

typedef void (*EnGamelupyActionFunc)(struct EnGamelupy*, PlayState*);

#define ACTOR_EN_GAMELUPY 0x163

#define EN_GAMELUPY_GET_TYPE(thisx) ((thisx)->params)

#define ENGAMELUPY_TYPE_GREEN 0
#define ENGAMELUPY_TYPE_BLUE 1
#define ENGAMELUPY_POINTS 50

typedef struct EnGamelupy {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnGamelupyActionFunc actionFunc;
    /* 0x254 */ s32 type;
    /* 0x258 */ s16* minigameScore; // Pointer to shared memory location with actor EnLiftNuts
    /* 0x25C */ s16 collectedTimer;
    /* 0x25E */ s16 sparklesAngle;
    /* 0x260 */ s16 sparklesAngleStep;
    /* 0x262 */ char unk_262[0x2];
    /* 0x264 */ void* model; // MM3D's
} EnGamelupy;                // size = 0x268

extern ColliderCylinderInit sEnGamelupyCylinderInit; // 0x006763C0, mm's sCylinderInit
extern Color_RGBA8 sEnGamelupyPrimColor;             // 0x006763B8, mm's sPrimColor
extern Color_RGBA8 sEnGamelupyEnvColor;              // 0x006763BC, mm's sEnvColor

void EnGamelupy_Init(Actor* thisx, PlayState* play);                 // 0x426248
void EnGamelupy_FindSharedMemory(EnGamelupy* self, PlayState* play); // 0x4D8B0C
void EnGamelupy_Idle(EnGamelupy* self, PlayState* play);             // 0x357F10
void EnGamelupy_Collected(EnGamelupy* self, PlayState* play);        // 0x320BA8
void EnGamelupy_Update(Actor* thisx, PlayState* play2);              // 0x47D7A0
void FUN_00426384(Actor* thisx, PlayState* play);                    // 0x426384, mm's EnGamelupy_Destroy

#ifdef __cplusplus
}
#endif

#endif
