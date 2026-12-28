// Nejiron, the rolling rock that explodes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Baguo/z_en_baguo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BAGUO_H
#define MM3D_Z_EN_BAGUO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBaguo;

typedef void (*EnBaguoActionFunc)(struct EnBaguo*, PlayState*);

typedef enum {
    /* 0 */ NEJIRON_ACTION_INACTIVE,   // The Nejiron is either underground or emerging from underground
    /* 1 */ NEJIRON_ACTION_ACTIVE,     // The Nejiron is above ground and actively chasing the player
    /* 2 */ NEJIRON_ACTION_RETREATING, // The Nejiron is burrowing back underground
    /* 3 */ NEJIRON_ACTION_EXPLODING   // The Nejiron has detonated
} NejironAction;

typedef enum {
    /* 0 */ NEJIRON_DIRECTION_RIGHT,
    /* 1 */ NEJIRON_DIRECTION_LEFT
} NejironRollDirection;

#define NA_SE_EN_BAKUO_VOICE 0x1000563

typedef struct EnBaguo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x130];
    /* 0x328 */ EnBaguoActionFunc actionFunc;
    /* 0x32C */ char unk_32C[0x4];
    /* 0x330 */ s16 timer;
    /* 0x332 */ s16 action;
    /* 0x334 */ s16 zRollDirection;
    /* 0x336 */ char unk_336[0x2];
    /* 0x338 */ f32 maxDistanceFromHome;
    /* 0x33C */ u8 bouncedFlag;
    /* 0x340 */ Vec3f currentRotation;
    /* 0x34C */ Vec3f targetRotation;
    /* 0x358 */ ColliderJntSph collider;
} EnBaguo;

void EnBaguo_EmergeFromUnderground(EnBaguo* self, PlayState* play);            // 0x56C7B0
void EnBaguo_Idle(EnBaguo* self, PlayState* play);                             // 0x305F44
void EnBaguo_DrawBody(Actor* thisx, PlayState* play);                          // 0x3F5698
void EnBaguo_Roll(EnBaguo* self, PlayState* play);                             // 0x3060EC
void EnBaguo_RetreatUnderground(EnBaguo* self, PlayState* play);               // 0x554928
void EnBaguo_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x50D058

#ifdef __cplusplus
}
#endif

#endif
