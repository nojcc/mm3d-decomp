// Skull Kid. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Zl4/z_en_zl4.h,
// as far as EnZl4_Update reads it. The actor is 0x1F8. The action is 4 bytes after the skeleton.
#ifndef MM3D_Z_EN_ZL4_H
#define MM3D_Z_EN_ZL4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZl4;

typedef void (*EnZl4ActionFunc)(struct EnZl4*, PlayState*);

typedef struct EnZl4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ EnZl4ActionFunc actionFunc;
} EnZl4;

void FUN_00483410(Actor* thisx, PlayState* play); // 0x483410 mm's EnZl4_Update

#ifdef __cplusplus
}
#endif

#endif
