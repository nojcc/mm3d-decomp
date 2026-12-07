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

#define EN_OKUTA_GET_TYPE(thisx) ((thisx)->params)

typedef enum EnOkutaType {
    /* 0 */ EN_OKUTA_TYPE_RED_OCTOROK,
    /* 1 */ EN_OKUTA_TYPE_BLUE_OCTOROK
} EnOkutaType;

typedef struct EnOkuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x620];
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
} EnOkuta;

extern struct AnimationHeader* gOctorokShootAnim; // 0x0067F944, a handle
extern struct AnimationHeader* gOctorokDieAnim;   // 0x0067F948, a handle
extern struct AnimationHeader* gOctorokHideAnim;  // 0x0067F94C, a handle
extern struct AnimationHeader* gOctorokFloatAnim; // 0x0067F950, a handle
extern struct AnimationHeader* gOctorokHitAnim;   // 0x0067F958, a handle

void EnOkuta_Damaged(EnOkuta* self, PlayState* play);    // 0x2788EC
void EnOkuta_Frozen(EnOkuta* self, PlayState* play);     // 0x565214
void EnOkuta_Shoot(EnOkuta* self, PlayState* play);      // 0x2723A4
void EnOkuta_Float(EnOkuta* self, PlayState* play);      // 0x251450
void EnOkuta_Spin(EnOkuta* self, PlayState* play);       // 0x27EDD8
void EnOkuta_Hide(EnOkuta* self, PlayState* play);       // 0x33E6DC
void EnOkuta_SetupShoot(EnOkuta* self, PlayState* play); // 0x37991C
void EnOkuta_SetupWaitToAppear(EnOkuta* self);           // 0x30B910
void EnOkuta_Die(EnOkuta* self, PlayState* play);        // 0x54F080

#ifdef __cplusplus
}
#endif

#endif
