// The Majora balloon. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Encount2/z_en_encount2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ENCOUNT2_H
#define MM3D_Z_EN_ENCOUNT2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEncount2;

#define EN_ENCOUNT2_EFFECT_COUNT 20

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_LARGE_EXPLOSION 1

typedef struct EnEncount2Effect {
    /* 0x00 */ u8 isEnabled;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ u8 unk10[0x4];
    /* 0x14 */ s16 alpha;
    /* 0x16 */ s16 alphaFadeDelay; // frame count before alpha fade starts
    /* 0x18 */ Vec3f velocity;
    /* 0x24 */ Vec3f accel;
    /* 0x30 */ f32 scale;
} EnEncount2Effect; // size = 0x34

typedef void (*EnEncount2ActionFunc)(struct EnEncount2*, PlayState*);

typedef struct EnEncount2 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnEncount2ActionFunc actionFunc;
    /* 0x210 */ s16 deathTimer;
    /* 0x212 */ s16 isPopped;
    /* 0x214 */ s16 switchFlag;
    /* 0x218 */ f32 scale;
    /* 0x21C */ f32 oscillationAngle;
    /* 0x220 */ ColliderJntSph collider;
    /* 0x240 */ ColliderJntSphElement colElement;
    /* 0x290 */ EnEncount2Effect effects[EN_ENCOUNT2_EFFECT_COUNT];
    /* 0x6A0 */ Model* unk_6A0;     // MM3D's: a model
    /* 0x6A4 */ Model* unk_6A4;     // MM3D's: a model
    /* 0x6A8 */ Model* unk_6A8[20]; // MM3D's: models
} EnEncount2;

void EnEncount2_Init(Actor* thisx, PlayState* play);       // 0x42504C
void EnEncount2_Idle(EnEncount2* self, PlayState* play);   // 0x56F4CC
void EnEncount2_Popped(EnEncount2* self, PlayState* play); // 0x24C974
void EnEncount2_Die(EnEncount2* self, PlayState* play);    // 0x2F9A78

#ifdef __cplusplus
}
#endif

#endif
