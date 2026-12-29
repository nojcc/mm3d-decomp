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

typedef struct NejironEffect {
    /* 0x00 */ u8 isEnabled;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f velocity;
    /* 0x1C */ Vec3f accel;
    /* 0x28 */ Vec3s rot;
    /* 0x30 */ f32 scale;
    /* 0x34 */ s16 timer;
} NejironEffect; // size = 0x38

typedef struct EnBaguo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x68];
    /* 0x2EC */ Model* effectModels[15]; // MM3D's, one for each effect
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
    /* 0x378 */ char unk_378[0x50];
    /* 0x3C8 */ NejironEffect effects[15]; // mm has 30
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
