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

extern struct AnimationHeader* gOctorokHitAnim; // 0x0067F958, a handle

void EnOkuta_Damaged(EnOkuta* self, PlayState* play); // 0x2788EC
void EnOkuta_Frozen(EnOkuta* self, PlayState* play);  // 0x565214

#ifdef __cplusplus
}
#endif

#endif
