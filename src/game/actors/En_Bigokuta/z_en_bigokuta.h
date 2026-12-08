// The Big Octo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGOKUTA_H
#define MM3D_Z_EN_BIGOKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigokuta;

typedef void (*EnBigokutaActionFunc)(struct EnBigokuta*, PlayState*);

typedef struct EnBigokuta {
    /* 0x000 */ Actor actor; // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x7BC];
    /* 0xA40 */ EnBigokutaActionFunc actionFunc;
    /* 0xA44 */ char unk_A44[0x2];
    /* 0xA46 */ s16 timer;
    /* 0xA48 */ char unk_A48[0x10];
    /* 0xA58 */ Vec3f playerPos;
    /* 0xA64 */ Vec3f playerHoldPos;
} EnBigokuta; // size = 0xA70 (at least)

extern struct AnimationHeader* gBigOctoIdleAnim; // 0x00670EE0, a handle

void EnBigokuta_SetupIdle(EnBigokuta* self);                         // 0x30BEF8
void EnBigokuta_SuckInPlayer(EnBigokuta* self, PlayState* play);     // 0x24DE40
void EnBigokuta_UpdateOrSetupCam(EnBigokuta* self, PlayState* play); // 0x43C2E0
void EnBigokuta_HoldPlayer(EnBigokuta* self, PlayState* play);       // 0x255DB8

#ifdef __cplusplus
}
#endif

#endif
