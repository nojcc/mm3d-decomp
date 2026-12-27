// The Guay. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Crow/z_en_crow.h, as far as
// the functions in this directory read it.
#ifndef MM3D_Z_EN_CROW_H
#define MM3D_Z_EN_CROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnCrow;

typedef void (*EnCrowActionFunc)(struct EnCrow*, PlayState*);

typedef struct EnCrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x340];
    /* 0x5C4 */ EnCrowActionFunc actionFunc;
    /* 0x5C8 */ char unk_5C8[0x2];
    /* 0x5CA */ s16 timer;
    /* 0x5CC */ s16 pitchTarget;
    /* 0x5CE */ s16 yawTarget;
    /* 0x5D0 */ ColliderJntSph collider;
} EnCrow;

#define GUAY_TYPE_NORMAL 0

void EnCrow_Draw(Actor* thisx, PlayState* play);     // 0x3CC8CC
void EnCrow_FlyIdle(EnCrow* self, PlayState* play);  // 0x53B530
void EnCrow_Respawn(EnCrow* self, PlayState* play);  // 0x2C78A4
void EnCrow_TurnAway(EnCrow* self, PlayState* play); // 0x27B46C
void EnCrow_SetupFlyIdle(EnCrow* self);              // 0x2C2EB4

#ifdef __cplusplus
}
#endif

#endif
