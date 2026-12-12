// Magic spin attack. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_M_Thunder/z_en_m_thunder.h, as far as EnMThunder_UnkType_Attack reads it.
#ifndef MM3D_Z_EN_M_THUNDER_H
#define MM3D_Z_EN_M_THUNDER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMThunder;

typedef struct EnMThunder {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x74];
    /* 0x26C */ f32 lightColorFrac;
    /* 0x270 */ f32 alphaFrac;
    /* 0x274 */ f32 scroll;
    /* 0x278 */ char unk_278[0x4];
    /* 0x27C */ f32 adjustLightsArg1;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ u16 timer;
    /* 0x286 */ char unk_286[0x2];
    /* 0x288 */ u8 chargingAlpha;
    /* 0x289 */ u8 scaleTarget;
} EnMThunder;

void EnMThunder_UnkType_Attack(EnMThunder* self, PlayState* play); // 0x2AB3A4

#ifdef __cplusplus
}
#endif

#endif
