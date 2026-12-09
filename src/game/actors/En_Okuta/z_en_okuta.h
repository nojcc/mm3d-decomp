// The Octorok. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Okuta/z_en_okuta.h, as far
// as it is used. MM3D has no joint tables between timer and drawDmgEffAlpha.
#ifndef MM3D_Z_EN_OKUTA_H
#define MM3D_Z_EN_OKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOkuta;

typedef void (*EnOkutaActionFunc)(struct EnOkuta*, PlayState*);

#define EN_OKUTA_BODYPART_MAX 10
#define TATL_HINT_ID_OCTOROK 0x42 // MM3D's hint id

// mm's limbs (object_okuta), counted with OCTOROK_LIMB_NONE; MM3D's skeleton has no NONE limb, so its limb indices
// are one less and its joint tables hold 15.
#define OCTOROK_LIMB_HEAD 14
#define OCTOROK_LIMB_SNOUT 15
#define OCTOROK_LIMB_MAX 16

#define EN_OKUTA_GET_TYPE(thisx) ((thisx)->params)

typedef enum EnOkutaType {
    /* 0 */ EN_OKUTA_TYPE_RED_OCTOROK,
    /* 1 */ EN_OKUTA_TYPE_BLUE_OCTOROK,
    /* 16 */ EN_OKUTA_TYPE_PROJECTILE_BASE = 16,
    /* 16 */ EN_OKUTA_TYPE_RED_PROJECTILE = EN_OKUTA_TYPE_PROJECTILE_BASE,
    /* 17 */ EN_OKUTA_TYPE_BLUE_PROJECTILE
} EnOkutaType;

#define EN_OKUTA_GET_NUM_CONSECUTIVE_PROJECTILES(thisx) (((thisx)->params >> 8) & 0xFF)

typedef enum EnOkutaBodyPart {
    /* 0 */ EN_OKUTA_BODYPART_BODY,
    /* 1 */ EN_OKUTA_BODYPART_FRONT_LEFT_ARM_END,
    /* 2 */ EN_OKUTA_BODYPART_FRONT_RIGHT_ARM_END,
    /* 3 */ EN_OKUTA_BODYPART_BACK_LEFT_ARM_END,
    /* 4 */ EN_OKUTA_BODYPART_BACK_RIGHT_ARM_END,
    /* 5 */ EN_OKUTA_BODYPART_SNOUT,
    /* 6 */ EN_OKUTA_BODYPART_HEAD
} EnOkutaBodyPart;

typedef struct EnOkuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[OCTOROK_LIMB_MAX - 1];
    /* 0x590 */ SkelJoint morphTable[OCTOROK_LIMB_MAX - 1];
    /* 0x89C */ void* model; // MM3D's: the projectile's model (FUN_001f4fec)
    /* 0x8A0 */ EnOkutaActionFunc actionFunc;
    /* 0x8A4 */ u8 drawDmgEffType;
    /* 0x8A6 */ s16 timer;
    /* 0x8A8 */ s16 numConsecutiveProjectiles;
    /* 0x8AC */ f32 drawDmgEffAlpha;
    /* 0x8B0 */ f32 drawDmgEffScale;
    /* 0x8B4 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x8B8 */ f32 jumpHeight;
    /* 0x8BC */ Vec3f headScale;
    /* 0x8C8 */ Vec3f bodyPartsPos[EN_OKUTA_BODYPART_MAX];
    /* 0x940 */ ColliderCylinder collider;
    /* 0x998 */ void* unk_998; // MM3D's: made in EnOkuta_Init, passed to FUN_005dfd80 and FUN_005dfc9c
} EnOkuta;                     // size = 0x99C

// The skeleton and the animations are handles, z_en_okuta.cpp's first data, in this order.
extern void* gOctorokSkel;                         // 0x0067F940
extern struct AnimationHeader* gOctorokShootAnim;  // 0x0067F944
extern struct AnimationHeader* gOctorokDieAnim;    // 0x0067F948
extern struct AnimationHeader* gOctorokHideAnim;   // 0x0067F94C
extern struct AnimationHeader* gOctorokFloatAnim;  // 0x0067F950
extern struct AnimationHeader* gOctorokAppearAnim; // 0x0067F954
extern struct AnimationHeader* gOctorokHitAnim;    // 0x0067F958

void EnOkuta_Update(Actor* thisx, PlayState* play);            // 0x3FF220
void EnOkuta_Draw(Actor* thisx, PlayState* play);              // 0x3FF068
void EnOkuta_WaitToAppear(EnOkuta* self, PlayState* play);     // 0x56CC4C
void EnOkuta_Appear(EnOkuta* self, PlayState* play);           // 0x2CA434
void EnOkuta_WaitToRespawn(EnOkuta* self, PlayState* play);    // 0x3BCF9C
void EnOkuta_Projectile_Fly(EnOkuta* self, PlayState* play);   // 0x563A7C
void EnOkuta_Projectile_Update(Actor* thisx, PlayState* play); // 0x4B9A78
void EnOkuta_Damaged(EnOkuta* self, PlayState* play);          // 0x2788EC
void EnOkuta_Frozen(EnOkuta* self, PlayState* play);           // 0x565214
void EnOkuta_Shoot(EnOkuta* self, PlayState* play);            // 0x2723A4
void EnOkuta_Float(EnOkuta* self, PlayState* play);            // 0x251450
void EnOkuta_Spin(EnOkuta* self, PlayState* play);             // 0x27EDD8
void EnOkuta_Hide(EnOkuta* self, PlayState* play);             // 0x33E6DC
void EnOkuta_SetupShoot(EnOkuta* self, PlayState* play);       // 0x37991C
void EnOkuta_SetupWaitToAppear(EnOkuta* self);                 // 0x30B910
void EnOkuta_Die(EnOkuta* self, PlayState* play);              // 0x54F080

#ifdef __cplusplus
}
#endif

#endif
