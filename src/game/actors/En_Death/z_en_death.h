// Gomess. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Death/z_en_death.h, as far as
// the functions in this tree read it.
#ifndef MM3D_Z_EN_DEATH_H
#define MM3D_Z_EN_DEATH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's offsets (EnMinideath_Intro1).
typedef struct EnDeath {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0280 */ char unk_0280[0x9350];
    /* 0x95D0 */ s16 actionTimer;
    /* 0x95D2 */ char unk_95D2[0x6];
    /* 0x95D8 */ s16 coreRotation;
    /* 0x95DA */ char unk_95DA[0xE];
    /* 0x95E8 */ f32 coreVelocity;
} EnDeath;

void EnDeath_BatSwarm(EnDeath* self, PlayState* play); // 0x54D030
void EnDeath_Dead(EnDeath* self, PlayState* play);     // 0x5394D0
void EnDeath_SetupApproachPlayer(EnDeath* self);       // 0x2C2F8C

#ifdef __cplusplus
}
#endif

#endif
