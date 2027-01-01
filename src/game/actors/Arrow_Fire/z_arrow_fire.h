// The fire on a Fire Arrow. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Arrow_Fire/z_arrow_fire.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ARROW_FIRE_H
#define MM3D_Z_ARROW_FIRE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ArrowFire;

typedef void (*ArrowFireActionFunc)(struct ArrowFire*, PlayState*);

typedef struct ArrowFire {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderQuad collider1;
    /* 0x278 */ ColliderQuad collider2;
    /* 0x2F8 */ Vec3f firedPos;
    /* 0x304 */ f32 height;
    /* 0x308 */ f32 screenFillIntensity;
    /* 0x30C */ ArrowFireActionFunc actionFunc;
    /* 0x310 */ s16 radius;
    /* 0x312 */ u16 timer;
    /* 0x314 */ u8 alpha;
    /* 0x315 */ char unk_315[0x3];
    /* 0x318 */ Model* model; // MM3D only
} ArrowFire;

// The player's stateFlags1 bits while FUN_00381e3c keeps the fire alive (MM3D only).
#define ARROW_FIRE_KEEP_STATE1 0x300006C0

void FUN_00381e3c(ArrowFire* self, PlayState* play);  // 0x381E3C
void FUN_003f0a00(Actor* thisx, PlayState* play);     // 0x3F0A00: mm's ArrowFire_Init
void FUN_0058bcec(ArrowFire* self, PlayState* play);  // 0x58BCEC: mm's FireArrow_ChargeAndWait
void FireArrow_Hit(ArrowFire* self, PlayState* play); // 0x25DFC4
void FireArrow_Fly(ArrowFire* self, PlayState* play); // 0x25DBB4

#ifdef __cplusplus
}
#endif

#endif
