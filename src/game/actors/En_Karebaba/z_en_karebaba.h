// The Wilted Deku Baba. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.h, as far as it is used. MM3D has no joint tables before
// drawDmgEffType.
#ifndef MM3D_Z_EN_KAREBABA_H
#define MM3D_Z_EN_KAREBABA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKarebaba;

typedef void (*EnKarebabaActionFunc)(struct EnKarebaba*, PlayState*);

#define KAREBABA_BODYPART_MAX 4

#define DEKUBABA_LIMB_MAX 3 // MM3D's skeleton

typedef struct EnKarebaba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[DEKUBABA_LIMB_MAX];
    /* 0x320 */ SkelJoint morphTable[DEKUBABA_LIMB_MAX];
    /* 0x3BC */ void* stemTopModel;    // MM3D's: FUN_001f4fec's, the object's model 1 (mm's gDekuBabaStemTopDL)
    /* 0x3C0 */ void* stemMiddleModel; // model 2 (gDekuBabaStemMiddleDL)
    /* 0x3C4 */ void* stemBaseModel;   // model 3 (gDekuBabaStemBaseDL)
    /* 0x3C8 */ void* stickDropModel;  // model 5 (gDekuBabaStickDropDL)
    /* 0x3CC */ void* baseLeavesModel; // model 4 (gDekuBabaBaseLeavesDL)
    /* 0x3D0 */ EnKarebabaActionFunc actionFunc;
    /* 0x3D4 */ u8 drawDmgEffType;
    /* 0x3D6 */ s16 timer;
    /* 0x3D8 */ f32 drawDmgEffAlpha;
    /* 0x3DC */ f32 drawDmgEffScale;
    /* 0x3E0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x3E4 */ Vec3f bodyPartsPos[KAREBABA_BODYPART_MAX];
    /* 0x414 */ CollisionPoly* boundFloor;
    /* 0x418 */ ColliderCylinder attackCollider;
    /* 0x470 */ ColliderCylinder hurtCollider;
} EnKarebaba;

void EnKarebaba_Init(Actor* thisx, PlayState* play);             // 0x42BD68
void EnKarebaba_Destroy(Actor* thisx, PlayState* play);          // 0x42BF50
void EnKarebaba_Update(Actor* thisx, PlayState* play2);          // 0x47F3A4
void EnKarebaba_Draw(Actor* thisx, PlayState* play);             // 0x47EF50
void EnKarebaba_Idle(EnKarebaba* self, PlayState* play);         // 0x56FD28
void EnKarebaba_Awaken(EnKarebaba* self, PlayState* play);       // 0x5226E0
void EnKarebaba_SetupUpright(EnKarebaba* self);                  // 0x3BD924
void EnKarebaba_Dead(EnKarebaba* self, PlayState* play);         // 0x3BCF28
void EnKarebaba_DeadItemDrop(EnKarebaba* self, PlayState* play); // 0x335ED0
void EnKarebaba_Regrow(EnKarebaba* self, PlayState* play);       // 0x2A8170
void EnKarebaba_SetupIdle(EnKarebaba* self);                     // 0x30C2A0
void EnKarebaba_Dying(EnKarebaba* self, PlayState* play);        // 0x55566C
void EnKarebaba_ShrinkDie(EnKarebaba* self, PlayState* play);    // 0x33B58C
void EnKarebaba_Retract(EnKarebaba* self, PlayState* play);      // 0x27EB44
void EnKarebaba_Spin(EnKarebaba* self, PlayState* play);         // 0x27EFC0
void EnKarebaba_Upright(EnKarebaba* self, PlayState* play);      // 0x2A9EBC
void EnKarebaba_Grow(EnKarebaba* self, PlayState* play);         // 0x2C838C

#define ENKAREBABA_0 0
#define ENKAREBABA_1 1
#define KAREBABA_MINI 2

#define KAREBABA_DMGEFF_FIRE 2
#define KAREBABA_DMGEFF_ICE 3
#define KAREBABA_DMGEFF_LIGHT 4
#define KAREBABA_DMGEFF_ELECTRIC 5

#define NA_SE_EN_DEKU_WAKEUP 0x100064A  // MM3D's id
#define NA_SE_EN_DEKU_JR_DEAD 0x10004CA // MM3D's id

// mm's per-frame step scaled for 30 frames a second.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

#define TATL_HINT_ID_MINI_BABA 0x02        // mm's and MM3D's hint id
#define TATL_HINT_ID_WILTED_DEKU_BABA 0x09 // mm's and MM3D's hint id
#ifndef MASS_HEAVY
#define MASS_HEAVY 0xFE
#endif

// En_Clear_Tag's params (mm's z_en_clear_tag.h).
#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_SMALL_LIGHT_RAYS 3

#ifdef __cplusplus
}
#endif

#endif
