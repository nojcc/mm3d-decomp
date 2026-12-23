// The Iron Knuckle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ik/z_en_ik.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IK_H
#define MM3D_Z_EN_IK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIk;

typedef void (*EnIkActionFunc)(struct EnIk*, PlayState*);

typedef struct EnIk {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_284[0xBF4];
    /* 0x0E78 */ EnIkActionFunc actionFunc;
    /* 0x0E7C */ u8 unk_E7C;
    /* 0x0E7D */ char unk_E7D[0x1];
    /* 0x0E7E */ s16 timer;
    /* 0x0E80 */ char unk_E80[0x190];
    /* 0x1010 */ ColliderTris colliderTris;
} EnIk;

void EnIk_Block(EnIk* self, PlayState* play);

// mm's EnIk_CheckActions by EnIk_Block's call; FUN_00444140 (src/game/actor_unknown_00444140.cpp) calls it too.
void FUN_00376e60(EnIk* self, PlayState* play); // 0x376E60

#ifdef __cplusplus
}
#endif

#endif
