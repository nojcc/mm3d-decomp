// Gomess's bats. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Minideath/z_en_minideath.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MINIDEATH_H
#define MM3D_Z_EN_MINIDEATH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMinideath;

typedef void (*EnMinideathActionFunc)(struct EnMinideath*, PlayState*);

#define MINIDEATH_ACTION_CONTINUE 0

typedef struct EnMinideath {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMinideathActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ s16 timer;
    /* 0x202 */ s16 spawnShapeYaw;
    /* 0x204 */ s16 attackTimer;
    /* 0x206 */ Vec3s moveDirection;
    /* 0x20C */ f32 initialHeightDiffFromParent;
} EnMinideath;

void EnMinideath_Scatter(EnMinideath* self, PlayState* play); // 0x27C1CC
void EnMinideath_Return(EnMinideath* self, PlayState* play);  // 0x27EC24

#ifdef __cplusplus
}
#endif

#endif
