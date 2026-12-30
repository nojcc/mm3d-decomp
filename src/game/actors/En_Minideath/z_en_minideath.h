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
#define MINIDEATH_ACTION_START_SWARM 3
#define MINIDEATH_ACTION_SWARM 4
#define MINIDEATH_ACTION_INTRO_1 7
#define MINIDEATH_ACTION_INTRO_2 8
#define MINIDEATH_ACTION_INTRO_3 9

#define MINIDEATH_NUM_EFFECTS 3

typedef struct MiniDeathEffect {
    /* 0x00 */ u8 animFrame;
    /* 0x01 */ u8 state;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f vel;
    /* 0x1C */ Vec3s angle;
    /* 0x22 */ s16 timer;
} MiniDeathEffect; // size = 0x24

typedef struct EnMinideath {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMinideathActionFunc actionFunc;
    /* 0x1FC */ u8 number;
    /* 0x1FD */ u8 crowdState;
    /* 0x1FE */ char unk_1FE[0x2];
    /* 0x200 */ s16 timer;
    /* 0x202 */ s16 spawnShapeYaw;
    /* 0x204 */ s16 attackTimer;
    /* 0x206 */ Vec3s moveDirection;
    /* 0x20C */ f32 initialHeightDiffFromParent;
    /* 0x210 */ Actor* targetActor;
    /* 0x214 */ MiniDeathEffect effects[MINIDEATH_NUM_EFFECTS];
    /* 0x280 */ ColliderJntSph collider;
} EnMinideath;

void EnMinideath_Scatter(EnMinideath* self, PlayState* play);       // 0x27C1CC
void EnMinideath_SwarmFollower(EnMinideath* self, PlayState* play); // 0x27449C
void EnMinideath_CrowdParent(EnMinideath* self, PlayState* play);   // 0x53C498
void EnMinideath_Return(EnMinideath* self, PlayState* play);        // 0x27EC24
void EnMinideath_Intro1(EnMinideath* self, PlayState* play);        // 0x27F318
void EnMinideath_Intro2(EnMinideath* self, PlayState* play);        // 0x3BD3EC
void EnMinideath_Intro3(EnMinideath* self, PlayState* play);        // 0x2FBF08
void EnMinideath_PreBattle(EnMinideath* self, PlayState* play);     // 0x306760

static inline void EnMinideath_UpdateCrowdState(EnMinideath* self, s32 crowdParent) {
    // If the state is changed to the same as before, don't update the count
    if (self->crowdState != crowdParent) {
        self->crowdState = crowdParent;

        // Gomess params stores the number of crowding bats
        if (crowdParent == true) {
            self->actor.parent->params++;
        } else {
            self->actor.parent->params--;
        }
    }
}

static inline void EnMinideath_SetupIntro3(EnMinideath* self) {
    s32 i;

    self->actor.speed = 0.0f;
    EnMinideath_UpdateCrowdState(self, true);

    for (i = 0; i < MINIDEATH_NUM_EFFECTS; i++) {
        self->effects[i].timer = 0;
    }
    self->actionFunc = EnMinideath_Intro3;
}

static inline void EnMinideath_SetupCrowdParent(EnMinideath* self) {
    self->actor.speed = 0.0f;
    self->actor.shape.rot.x = 0;
    self->actionFunc = EnMinideath_CrowdParent;
}

#ifdef __cplusplus
}
#endif

#endif
