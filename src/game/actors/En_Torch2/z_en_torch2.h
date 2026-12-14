// A respawn point dropped by a fairy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Torch2/z_en_torch2.h. The actor is 0x1F8, so the collider starts at 0x1F8.
#ifndef MM3D_Z_EN_TORCH2_H
#define MM3D_Z_EN_TORCH2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTorch2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ u8 state;
    /* 0x251 */ u8 framesUntilNextState;
    /* 0x252 */ s16 alpha;
} EnTorch2;

typedef enum {
    /* 0 */ TORCH2_STATE_INITIALIZED,
    /* 1 */ TORCH2_STATE_FADING_IN,
    /* 2 */ TORCH2_STATE_SOLID,
    /* 3 */ TORCH2_STATE_IDLE,
    /* 4 */ TORCH2_STATE_DYING
} EnTorch2State;

void EnTorch2_Update(Actor* thisx, PlayState* play);      // 0x432D70
void EnTorch2_UpdateDeath(Actor* thisx, PlayState* play); // 0x4CD42C
void EnTorch2_UpdateIdle(Actor* thisx, PlayState* play);  // 0x4E4590

#ifdef __cplusplus
}
#endif

#endif
