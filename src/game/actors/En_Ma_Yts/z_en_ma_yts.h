// Romani at the ranch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA_YTS_H
#define MM3D_Z_EN_MA_YTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMaYts;

typedef void (*EnMaYtsActionFunc)(struct EnMaYts*, PlayState*);

typedef struct EnMaYts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnMaYtsActionFunc actionFunc;
    /* 0x480 */ char unk_480[0xAAA];
    /* 0xF2A */ s16 overrideEyeTexIndex; // If non-zero, then this index will be used instead of eyeTexIndex
    /* 0xF2C */ s16 eyeTexIndex;
    /* 0xF2E */ s16 unk_F2E; // mm's unk_32C
    /* 0xF30 */ s16 mouthTexIndex;
} EnMaYts;

void EnMaYts_StartDialogue(EnMaYts* self, PlayState* play); // 0x42D420

#ifdef __cplusplus
}
#endif

#endif
