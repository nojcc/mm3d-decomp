// An Octorok of the Town Shooting Gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.h, at MM3D's offsets.
#ifndef MM3D_Z_EN_SYATEKI_OKUTA_H
#define MM3D_Z_EN_SYATEKI_OKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSyatekiOkuta;

typedef void (*EnSyatekiOkutaActionFunc)(struct EnSyatekiOkuta*, PlayState*);

#define OCTOROK_LIMB_MAX 15 // MM3D's skeleton's joint count (the joint tables' length)

typedef struct EnSyatekiOkuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ EnSyatekiOkutaActionFunc actionFunc;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ Vec3f headScale;
    /* 0x2EC */ SkelJoint jointTable[OCTOROK_LIMB_MAX];
    /* 0x5F8 */ SkelJoint morphTable[OCTOROK_LIMB_MAX];
    /* 0x904 */ s16 deathTimer;
    /* 0x906 */ s16 type;
    /* 0x908 */ char unk_908[0x2];
    /* 0x90A */ s16 hitResultAlpha;
    /* 0x90C */ struct Model* circleModel; // MM3D's: the circle a hit red Octorok shows (FUN_001f4fec's)
    /* 0x910 */ struct Model* crossModel;  // MM3D's: the cross a hit blue Octorok shows
} EnSyatekiOkuta;                          // size = 0x914

// The skeleton's animations, by index (mm's object_okuta animations).
#define SG_OCTO_ANIM_SHOOT ((struct AnimationHeader*)0)  // mm's gOctorokShootAnim
#define SG_OCTO_ANIM_DIE ((struct AnimationHeader*)1)    // mm's gOctorokDieAnim
#define SG_OCTO_ANIM_HIDE ((struct AnimationHeader*)2)   // mm's gOctorokHideAnim
#define SG_OCTO_ANIM_FLOAT ((struct AnimationHeader*)3)  // mm's gOctorokFloatAnim
#define SG_OCTO_ANIM_HIT ((struct AnimationHeader*)4)    // mm's gOctorokHitAnim
#define SG_OCTO_ANIM_APPEAR ((struct AnimationHeader*)5) // mm's gOctorokAppearAnim

typedef enum ShootingGalleryOctorokType {
    /* 0 */ SG_OCTO_TYPE_NONE,
    /* 1 */ SG_OCTO_TYPE_RED,
    /* 2 */ SG_OCTO_TYPE_BLUE,
    /* 3 */ SG_OCTO_TYPE_MAX
} ShootingGalleryOctorokType;

typedef enum ShootingGalleryOctorokRow {
    /* 0 */ SG_OCTO_ROW_BACK,
    /* 1 */ SG_OCTO_ROW_CENTER,
    /* 2 */ SG_OCTO_ROW_FRONT,
    /* 3 */ SG_OCTO_ROW_MAX
} ShootingGalleryOctorokRow;

typedef enum ShootingGalleryOctorokColumn {
    /* 0 */ SG_OCTO_COL_LEFT,
    /* 1 */ SG_OCTO_COL_CENTER,
    /* 2 */ SG_OCTO_COL_RIGHT,
    /* 3 */ SG_OCTO_COL_MAX
} ShootingGalleryOctorokColumn;

#define SG_OCTO_GET_INDEX(thisx) ((thisx)->params & 0xF)
#define SG_OCTO_INDEX_FOR_POS(row, column) (((row) * SG_OCTO_COL_MAX) + (column))
#define SG_OCTO_INDEX_DIRECTLY_IN_FRONT(index) ((index) + SG_OCTO_COL_MAX)
#define SG_OCTO_GET_TYPE(octorokFlags, index) (((octorokFlags) >> ((index) * 2)) & SG_OCTO_TYPE_MAX)

// Indices into sAnimationInfo.
typedef enum ShootingGalleryOctorokAnimation {
    /* 0 */ SG_OCTO_ANIMINFO_SHOOT,
    /* 1 */ SG_OCTO_ANIMINFO_DIE,
    /* 2 */ SG_OCTO_ANIMINFO_HIDE,
    /* 3 */ SG_OCTO_ANIMINFO_FLOAT,
    /* 4 */ SG_OCTO_ANIMINFO_APPEAR,
    /* 5 */ SG_OCTO_ANIMINFO_HIT,
    /* 6 */ SG_OCTO_ANIMINFO_MAX
} ShootingGalleryOctorokAnimation;

void EnSyatekiOkuta_Init(Actor* thisx, PlayState* play);                               // 0x4CD158
void EnSyatekiOkuta_Destroy(Actor* thisx, PlayState* play);                            // 0x4CD3F0
void EnSyatekiOkuta_Update(Actor* thisx, PlayState* play);                             // 0x4E3E44
void EnSyatekiOkuta_Draw(Actor* thisx, PlayState* play);                               // 0x4E3C1C
void EnSyatekiOkuta_AttachToShootingGalleryMan(EnSyatekiOkuta* self, PlayState* play); // 0x4EF7E8
void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play);                  // 0x3EEDB0
void EnSyatekiOkuta_Hide(EnSyatekiOkuta* self, PlayState* play);                       // 0x3EECDC
void EnSyatekiOkuta_Float(EnSyatekiOkuta* self, PlayState* play);                      // 0x419FA0
void EnSyatekiOkuta_Appear(EnSyatekiOkuta* self, PlayState* play);                     // 0x472470
void EnSyatekiOkuta_Die(EnSyatekiOkuta* self, PlayState* play);                        // 0x3EE974

#ifdef __cplusplus
}
#endif

#endif
