// The Beavers' race rings. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Twig/z_en_twig.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TWIG_H
#define MM3D_Z_EN_TWIG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTwig;

typedef void (*EnTwigActionFunc)(struct EnTwig*, PlayState*);

#define RACERING_GET_PARAM_FE0(thisx) (((thisx)->params >> 9) & 0x7F)

typedef struct EnTwig {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnTwigActionFunc actionFunc;
    /* 0x210 */ char unk_210[0xC];
    /* 0x21C */ s32 unk_16C; // mm's names, after its offsets; likewise below
    /* 0x220 */ f32 unk_170;
    /* 0x224 */ f32 unk_174;
    /* 0x228 */ s16 unk_178;
    /* 0x22A */ u16 unk_17A;
    /* 0x22C */ char unk_22C[0x4];
    /* 0x230 */ Vec3f unk_180;
} EnTwig; // size = 0x23C

void func_80AC0D2C(EnTwig* self, PlayState* play); // 0x2C7228

#ifdef __cplusplus
}
#endif

#endif
