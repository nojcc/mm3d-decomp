// The Leevers of Termina Field's sand. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.h, as far as it is used.
#ifndef MM3D_Z_EN_NEO_REEBA_H
#define MM3D_Z_EN_NEO_REEBA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EN_NEO_REEBA_IS_LARGE(thisx) ((thisx)->params & 0x8000)

// The skeleton's limb count, as MM3D's Init passes it (mm's LEEVER_LIMB_MAX).
#define LEEVER_LIMB_MAX 8

struct EnNeoReeba;

typedef void (*EnNeoReebaActionFunc)(struct EnNeoReeba*, PlayState*);

typedef enum EnNeoReebaBodyPart {
    /* 0 */ EN_NEO_REEBA_BODYPART_0,
    /* 1 */ EN_NEO_REEBA_BODYPART_1,
    /* 2 */ EN_NEO_REEBA_BODYPART_2,
    /* 3 */ EN_NEO_REEBA_BODYPART_3,
    /* 4 */ EN_NEO_REEBA_BODYPART_MAX
} EnNeoReebaBodyPart;

typedef struct EnNeoReeba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[LEEVER_LIMB_MAX];
    /* 0x424 */ SkelJoint morphTable[LEEVER_LIMB_MAX];
    /* 0x5C4 */ u8 unk_5C4; // MM3D's: EnNeoReeba_WaitUnderground clears it
    /* 0x5C5 */ char unk_5C5[0x3];
    /* 0x5C8 */ ColliderCylinder collider;
    /* 0x620 */ EnNeoReebaActionFunc actionFunc;
    /* 0x624 */ Vec3f targetPos;
    /* 0x630 */ Vec3f velToTarget;
    /* 0x63C */ Vec3f bodyPartsPos[EN_NEO_REEBA_BODYPART_MAX];
    /* 0x66C */ f32 sinkRiseRate;
    /* 0x670 */ f32 rotationSpeed;
    /* 0x674 */ f32 drawEffectAlpha;
    /* 0x678 */ f32 drawEffectScale;
    /* 0x67C */ s16 rotationAngle;
    /* 0x67E */ s16 actionTimer;
    /* 0x680 */ s16 sfxTimer;
    /* 0x682 */ s16 stunTimer;
    /* 0x684 */ u8 drawEffectType;
    /* 0x685 */ s8 deathTimer; // MM3D's: frames from the death effects' end to Actor_Kill (-1 until they end)
} EnNeoReeba;                  // size = 0x688

void EnNeoReeba_Init(Actor* thisx, PlayState* play);                  // 0x45BFFC
void FUN_0045c230(Actor* thisx, PlayState* play);                     // 0x45C230
void EnNeoReeba_Update(Actor* thisx, PlayState* play);                // 0x4A1BFC
void EnNeoReeba_Draw(Actor* thisx, PlayState* play);                  // 0x4A1968
s32 FUN_00480270(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x480270
void EnNeoReeba_SetupWaitUnderground(EnNeoReeba* self);               // 0x4DA88C
void EnNeoReeba_WaitUnderground(EnNeoReeba* self, PlayState* play);   // 0x45C258
void EnNeoReeba_ChooseAction(EnNeoReeba* self, PlayState* play);      // 0x3A0804
void EnNeoReeba_Sink(EnNeoReeba* self, PlayState* play);              // 0x363724
void EnNeoReeba_RiseOutOfGround(EnNeoReeba* self, PlayState* play);   // 0x3FE7BC
void EnNeoReeba_Move(EnNeoReeba* self, PlayState* play);              // 0x3FE864
// Where mm calls EnNeoReeba_SetupChooseAction; its code is also EnWallmas_SetupReturnToCeiling's shape.
void FUN_00480414(EnNeoReeba* self);                                 // 0x480414
void EnNeoReeba_ReturnHome(EnNeoReeba* self, PlayState* play);       // 0x42E744
void EnNeoReeba_Frozen(EnNeoReeba* self, PlayState* play);           // 0x3FEA6C
void EnNeoReeba_DamageAnim(EnNeoReeba* self, PlayState* play);       // 0x3FE964
void EnNeoReeba_PlayDeathEffects(EnNeoReeba* self, PlayState* play); // 0x3A0550
void EnNeoReeba_SpawnIce(EnNeoReeba* self, PlayState* play);         // 0x4F56EC

#ifdef __cplusplus
}
#endif

#endif
