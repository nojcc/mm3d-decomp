// An arrow (or a Deku bubble). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Arrow/z_en_arrow.h, as far as the arrow effects (Arrow_Fire) read it. MM3D's unk_260
// and unk_261 are at 0x510 and 0x511 (mm's 0x260 and 0x261).
#ifndef MM3D_Z_EN_ARROW_H
#define MM3D_Z_EN_ARROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnArrow;

typedef void (*EnArrowActionFunc)(struct EnArrow*, PlayState*);

typedef struct EnArrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x28C];
    /* 0x510 */ u8 unk_260; // timer in OoT
    /* 0x511 */ u8 unk_261; // hitFlags in OoT
    /* 0x512 */ u8 unk_262; // mm's name, after its offset there
    /* 0x513 */ char unk_513[0x11];
    /* 0x524 */ EnArrowActionFunc actionFunc;
} EnArrow;

void FUN_001efc54(EnArrow* self, PlayState* play); // 0x1EFC54
void FUN_0025a198(EnArrow* self, PlayState* play); // 0x25A198, mm's func_8088B6B0
void FUN_002b42b4(EnArrow* self, PlayState* play); // 0x2B42B4
void FUN_003184f4(EnArrow* self, PlayState* play); // 0x3184F4, mm's func_8088AA98

#ifdef __cplusplus
}
#endif

#endif
