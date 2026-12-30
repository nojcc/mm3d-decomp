// Odolwa. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_01/z_boss_01.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_BOSS_01_H
#define MM3D_Z_BOSS_01_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Boss01;

typedef void (*Boss01ActionFunc)(struct Boss01*, PlayState*);

typedef struct Boss01 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ s16 frameCounter;
    /* 0x01FA */ u8 unk_01FA; // FUN_002fad48 clears it
    /* 0x01FB */ char unk_01FB[0x5];
    /* 0x0200 */ u8 shouldPerformFallingSlash; // mm's union; the falling slash is state 4
    /* 0x0201 */ char unk_0201[0x1];
    /* 0x0202 */ s16 timers[3];
    /* 0x0208 */ f32 animMorphFrames1;
    /* 0x020C */ f32 animMorphFrames2;
    /* 0x0210 */ s16 unk_0210; // FUN_0055b618 sets it to 2
    /* 0x0212 */ char unk_0212[0x3];
    /* 0x0215 */ u8 landedFromJump;
    /* 0x0216 */ char unk_0216[0x1];
    /* 0x0217 */ u8 lookAtPlayer;
    /* 0x0218 */ char unk_0218[0x4];
    /* 0x021C */ SkelAnime skelAnime;
    /* 0x02A8 */ char unk_02A8[0xA0];
    /* 0x0348 */ f32 animEndFrame;
    /* 0x034C */ f32 prevJumpVelocityY;
    /* 0x0350 */ f32 runTargetPosAngularVelocityY;
    /* 0x0354 */ f32 runTargetPosRotY;
    /* 0x0358 */ u8 swordAndShieldCollisionEnabled;
    /* 0x0359 */ u8 unk_359;
    /* 0x035A */ u8 swordState;
    /* 0x035B */ u8 canGuardOrEvade;
    /* 0x035C */ char unk_035C[0x6];
    /* 0x0362 */ u8 afterimageSpawnFrameMask;
    /* 0x0363 */ char unk_0363[0x1];
    /* 0x0364 */ f32 additionalVelocityX;
    /* 0x0368 */ f32 additionalVelocityZ;
    /* 0x036C */ char unk_036C[0x1044];
    /* 0x13B0 */ Vec3f feetPos[2];
    /* 0x13C8 */ char unk_13C8[0xC];
    /* 0x13D4 */ Boss01ActionFunc actionFunc;
    /* 0x13D8 */ Boss01ActionFunc prevActionFunc;
    /* 0x13DC */ char unk_13DC[0x844];
    /* 0x1C20 */ f32 bugDrawDmgEffScale;
    /* 0x1C24 */ f32 bugDrawDmgEffAlpha;
    /* 0x1C28 */ char unk_1C28[0x6E5];
    /* 0x230D */ u8 unk_230D;
    /* 0x230E */ char unk_230E[0x6];
    /* 0x2314 */ f32 unk_2314;
    /* 0x2318 */ s32 unk_2318; // FUN_002c2cec sets it to 1 the first time it could end
    /* 0x231C */ char unk_231C[0x38];
    /* 0x2354 */ s32 unk_2354; // FUN_002c2cec clears it once it reaches 300
} Boss01;

// From mm's z_boss_01.c.
#define ODOLWA_SWORD_STATE_ACTIVE 1 // Boss01.swordState
#define TIMER_AFTERIMAGE_DESPAWN 0

#define ODOLWA_EFFECT_COUNT 100

#define ODOLWA_EFFECT_NONE 0
#define ODOLWA_EFFECT_FALLING_BLOCK 1
#define ODOLWA_WAIT_READY 0
#define ODOLWA_WAIT_RANDOM 100
#define TIMER_CURRENT_ACTION 0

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
void Boss01_Stunned(Boss01* self, PlayState* play);                                    // 0x5666CC
void Boss01_Dazed(Boss01* self, PlayState* play);                                      // 0x27E030
void Boss01_SetupWait(Boss01* self, PlayState* play, s32 waitType);                    // 0x30C4F0
void Boss01_SetupJump(Boss01* self, PlayState* play, s32 arg2);                        // 0x2FDFBC
void Boss01_SpawnDustAtFeet(Boss01* self, PlayState* play, u8 dustSpawnFrameMask);     // 0x53808C
void Boss01_SpawnEffectFallingBlock(OdolwaEffect* effect, Vec3f* pos, s16 isFragment); // 0x2BD970
void Boss01_Run(Boss01* self, PlayState* play);                                        // 0x540E10
void Boss01_Jump(Boss01* self, PlayState* play);                                       // 0x55B26C
void Boss01_JumpLand(Boss01* self, PlayState* play);                                   // 0x2A6EAC
void Boss01_Bug_Dead(Boss01* self, PlayState* play);                                   // 0x2C1DE8
void FUN_0027a8c8(Boss01* self, PlayState* play);                                      // 0x27A8C8
void FUN_002fad48(Boss01* self, PlayState* play, s32 arg2);                            // 0x2FAD48
void FUN_002c2cec(Boss01* self, PlayState* play);                                      // 0x2C2CEC
void FUN_002c70a4(Boss01* self, PlayState* play, s32 arg2);                            // 0x2C70A4
void FUN_00335b70(Boss01* self, PlayState* play, s32 arg2);                            // 0x335B70
void FUN_00280148(Boss01* self, PlayState* play);                                      // 0x280148

#ifdef __cplusplus
}
#endif

#endif
