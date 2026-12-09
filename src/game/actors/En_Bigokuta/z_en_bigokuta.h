// The Big Octo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.h, at MM3D's offsets.
#ifndef MM3D_Z_EN_BIGOKUTA_H
#define MM3D_Z_EN_BIGOKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigokuta;

typedef void (*EnBigokutaActionFunc)(struct EnBigokuta*, PlayState*);

#define EN_BIGOKUTA_GET_SWITCH_FLAG(thisx) ((thisx)->params)

#define TATL_HINT_ID_BIG_OCTO 0x59

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, ovl_En_Clear_Tag/z_en_clear_tag.h.
#define CLEAR_TAG_LARGE_LIGHT_RAYS 4
#define CLEAR_TAG_PARAMS(type) (type)

#define EVENTINF_35 0x35
#define EVENTINF_41 0x41
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))

// MM3D's skeleton has no root limb (19 limbs to mm's 20), and its limbs are in another order (sLimbToBodyParts).
#define BIGOKUTA_LIMB_MAX 19

typedef enum BigokutaBodyPart {
    /*  0 */ BIGOKUTA_BODYPART_0,
    /*  1 */ BIGOKUTA_BODYPART_1,
    /*  2 */ BIGOKUTA_BODYPART_2,
    /*  3 */ BIGOKUTA_BODYPART_3,
    /*  4 */ BIGOKUTA_BODYPART_4,
    /*  5 */ BIGOKUTA_BODYPART_5,
    /*  6 */ BIGOKUTA_BODYPART_6,
    /*  7 */ BIGOKUTA_BODYPART_7,
    /*  8 */ BIGOKUTA_BODYPART_8,
    /*  9 */ BIGOKUTA_BODYPART_9,
    /* 10 */ BIGOKUTA_BODYPART_10,
    /* 11 */ BIGOKUTA_BODYPART_11,
    /* 12 */ BIGOKUTA_BODYPART_12,
    /* 13 */ BIGOKUTA_BODYPART_MAX
} BigokutaBodyPart;

typedef struct EnBigokuta {
    /* 0x000 */ Actor actor;                                          // mm's picto.actor
    /* 0x1F8 */ s32 (*validationFunc)(PlayState* play, Actor* thisx); // mm's picto.validationFunc
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ u8 unk_284;
    /* 0x288 */ SkelJoint jointTable[BIGOKUTA_LIMB_MAX];
    /* 0x664 */ SkelJoint morphTable[BIGOKUTA_LIMB_MAX];
    /* 0xA40 */ EnBigokutaActionFunc actionFunc;
    /* 0xA44 */ u8 drawDmgEffType;
    /* 0xA46 */ s16 timer;
    /* 0xA48 */ s16 subCamId;
    /* 0xA4A */ s16 csId;
    /* 0xA4C */ f32 drawDmgEffAlpha;
    /* 0xA50 */ f32 drawDmgEffScale;
    /* 0xA54 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xA58 */ Vec3f playerPos;
    /* 0xA64 */ Vec3f playerHoldPos;
    /* 0xA70 */ Vec3f subCamAt;
    /* 0xA7C */ Vec3f subCamEye;
    /* 0xA88 */ Vec3f bodyPartsPos[BIGOKUTA_BODYPART_MAX];
    /* 0xB24 */ ColliderCylinder shellCollider;
    /* 0xB7C */ ColliderCylinder bodyCollider;
} EnBigokuta; // size = 0xBD4

extern void* gBigOctoSkel;                                 // 0x00670ED4, a handle
extern struct AnimationHeader* gBigOctoRiseOutOfWaterAnim; // 0x00670ED8, a handle
extern struct AnimationHeader* gBigOctoDeathAnim;          // 0x00670EDC, a handle
extern struct AnimationHeader* gBigOctoIdleAnim;           // 0x00670EE0, a handle

void EnBigokuta_Init(Actor* thisx, PlayState* play);                                 // 0x42247C
void EnBigokuta_Destroy(Actor* thisx, PlayState* play);                              // 0x422648
void EnBigokuta_Update(Actor* thisx, PlayState* play);                               // 0x478274
void EnBigokuta_Draw(Actor* thisx, PlayState* play);                                 // 0x4780DC
s32 FUN_00260c28(PlayState* play, Actor* thisx);                                     // 0x260C28
void EnBigokuta_SetupIdle(EnBigokuta* self);                                         // 0x30BEF8
void EnBigokuta_Idle(EnBigokuta* self, PlayState* play);                             // 0x56EF5C
void EnBigokuta_RiseOutOfWater(EnBigokuta* self, PlayState* play);                   // 0x2A66BC
void EnBigokuta_SetupIdleAboveWater(EnBigokuta* self);                               // 0x3BD8F4
void EnBigokuta_IdleAboveWater(EnBigokuta* self, PlayState* play);                   // 0x2A9C80
void EnBigokuta_UpdateOrSetupCam(EnBigokuta* self, PlayState* play);                 // 0x43C2E0
void EnBigokuta_SuckInPlayer(EnBigokuta* self, PlayState* play);                     // 0x24DE40
void EnBigokuta_HoldPlayer(EnBigokuta* self, PlayState* play);                       // 0x255DB8
void EnBigokuta_PlayDeathCutscene(EnBigokuta* self, PlayState* play);                // 0x335CF8
void EnBigokuta_PlayDeathEffects(EnBigokuta* self, PlayState* play);                 // 0x55044C
s32 EnBigokuta_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3B6230
void EnBigokuta_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);    // 0x3B65D4

#ifdef __cplusplus
}
#endif

#endif
