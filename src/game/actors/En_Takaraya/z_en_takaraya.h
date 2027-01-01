// The Treasure Chest Shop's owner. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.h, as far as it is used.
#ifndef MM3D_Z_EN_TAKARAYA_H
#define MM3D_Z_EN_TAKARAYA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTakaraya;

typedef void (*EnTakarayaActionFunc)(struct EnTakaraya*, PlayState*);

#define EN_TAKARAYA_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 0x8) & 0xFF)
#define TAKARAYA_GET_TREASURE_FLAG(thisx) (1 << (thisx)->params)

typedef struct EnTakaraya {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[23];
    /* 0x730 */ SkelJoint morphTable[23];
    /* 0xBDC */ char unk_BDC[0x1F0];
    /* 0xDCC */ EnTakarayaActionFunc actionFunc;
    /* 0xDD0 */ u8 eyeTexIndex;
    /* 0xDD1 */ u8 unk2AD;
    /* 0xDD2 */ s16 timer;
    /* 0xDD4 */ s16 formSwitchFlag;
    /* 0xDD6 */ s16 switchFlag;
    /* 0xDD8 */ Vec3s headRot;
    /* 0xDDE */ u8 unk_DDE; // MM3D's; FUN_00432178 sets it (0x432364)
} EnTakaraya;

extern u16 D_80ADFB2C[]; // the text EnTakaraya_Wait offers, by form
extern u16 D_80ADFB50[]; // the text func_80ADF7CC goes on with, by form

void func_80ADF730(EnTakaraya* self, PlayState* play);   // 0x2A8228
void EnTakaraya_Talk(EnTakaraya* self, PlayState* play); // 0x27FD84
void EnTakaraya_Wait(EnTakaraya* self, PlayState* play); // 0x56FDC4
void func_80ADF654(EnTakaraya* self, PlayState* play);   // 0x539504
void func_80ADF520(EnTakaraya* self, PlayState* play);   // 0x559104
void func_80ADF338(EnTakaraya* self, PlayState* play);   // 0x336914
void func_80ADF7CC(EnTakaraya* self, PlayState* play);   // 0x3BCE00
void FUN_00432178(Actor* thisx, PlayState* play);        // 0x432178, mm's EnTakaraya_Init
void EnTakaraya_Destroy(Actor* thisx, PlayState* play);  // 0x4323C8

static inline void EnTakaraya_SetupWait(EnTakaraya* self) {
    if (FUN_00610858(&self->skelAnime) == 9) {
        FUN_00515538(&self->skelAnime, 12, 5.0f);
    }
    self->actionFunc = EnTakaraya_Wait;
}

static inline void EnTakaraya_SetupTalk(EnTakaraya* self) {
    self->actionFunc = EnTakaraya_Talk;
}

#ifdef __cplusplus
}
#endif

#endif
