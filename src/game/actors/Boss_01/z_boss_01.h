// Odolwa. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_01/z_boss_01.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_BOSS_01_H
#define MM3D_Z_BOSS_01_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Boss01 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ s16 frameCounter;
    /* 0x01FA */ char unk_01FA[0x8];
    /* 0x0202 */ s16 timers[3];
    /* 0x0208 */ char unk_0208[0x4];
    /* 0x020C */ f32 animMorphFrames2;
    /* 0x0210 */ char unk_0210[0xC];
    /* 0x021C */ SkelAnime skelAnime;
    /* 0x02A4 */ char unk_02A4[0x1];
    /* 0x02A5 */ u8 unk_2A5;
    /* 0x02A6 */ char unk_02A6[0xA2];
    /* 0x0348 */ f32 animEndFrame;
    /* 0x034C */ char unk_034C[0xF];
    /* 0x035B */ u8 canGuardOrEvade;
    /* 0x035C */ char unk_035C[0x8];
    /* 0x0364 */ f32 additionalVelocityX;
    /* 0x0368 */ f32 additionalVelocityZ;
    /* 0x036C */ char unk_036C[0x1044];
    /* 0x13B0 */ Vec3f feetPos[2];
} Boss01;

#define ODOLWA_EFFECT_COUNT 100

#define ODOLWA_EFFECT_NONE 0
#define ODOLWA_EFFECT_FALLING_BLOCK 1

// MM3D's offsets: from timer on, 2 bytes after mm's.
typedef struct OdolwaEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ f32 gravity;
    /* 0x1C */ s16 rotX;
    /* 0x1E */ s16 rotY;
    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ u8 type;
    /* 0x29 */ char unk_29[0x3];
    /* 0x2C */ s16 timer;
    /* 0x2E */ s16 isFallingBlockFragment;
    /* 0x30 */ s16 angularVelocityX;
    /* 0x32 */ s16 angularVelocityY;
    /* 0x34 */ f32 scale;
    /* 0x38 */ f32 alpha;
} OdolwaEffect; // size = 0x3C

extern Color_RGBA8 sBoss01DustPrimColor; // 0x0065E438, mm's sDustPrimColor
extern Color_RGBA8 sBoss01DustEnvColor;  // 0x0065E43C, mm's sDustEnvColor

void Boss01_Damaged(Boss01* self, PlayState* play);                                    // 0x53E9F0
void Boss01_Dazed(Boss01* self, PlayState* play);                                      // 0x27E030
void Boss01_SetupWait(Boss01* self, PlayState* play, s32 waitType);                    // 0x30C4F0
void Boss01_SetupJump(Boss01* self, PlayState* play, s32 arg2);                        // 0x2FDFBC
void Boss01_SpawnDustAtFeet(Boss01* self, PlayState* play, u8 dustSpawnFrameMask);     // 0x53808C
void Boss01_SpawnEffectFallingBlock(OdolwaEffect* effect, Vec3f* pos, s16 isFragment); // 0x2BD970

#ifdef __cplusplus
}
#endif

#endif
