// The storm the Ocarina calls. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Okarina_Effect/z_en_okarina_effect.h, as far as func_8096B174 reads it.
#ifndef MM3D_Z_EN_OKARINA_EFFECT_H
#define MM3D_Z_EN_OKARINA_EFFECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOkarinaEffect;

typedef void (*EnOkarinaEffectActionFunc)(struct EnOkarinaEffect*, PlayState*);

typedef struct EnOkarinaEffect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u16 timer;
    /* 0x1FA */ u16 unk_1FA; // MM3D's: what FUN_001b8398 returned before the storm
    /* 0x1FC */ EnOkarinaEffectActionFunc actionFunc;
} EnOkarinaEffect;

void func_8096B104(EnOkarinaEffect* self, PlayState* play); // 0x24C368
void func_8096B174(EnOkarinaEffect* self, PlayState* play); // 0x2706A0
void func_8096B1FC(EnOkarinaEffect* self, PlayState* play); // 0x27070C

#ifdef __cplusplus
}
#endif

#endif
