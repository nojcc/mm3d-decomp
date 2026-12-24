// The Goron switch actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Hakugin_Switch/z_bg_hakugin_switch.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKUGIN_SWITCH_H
#define MM3D_Z_BG_HAKUGIN_SWITCH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BGHAKUGINSWITCH_GET_7(thisx) ((thisx)->params & 7)
#define BGHAKUGINSWITCH_GET_20(thisx) (((thisx)->params >> 5) & 1) // MM3D only
#define BGHAKUGINSWITCH_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)

struct BgHakuginSwitch;

typedef void (*BgHakuginSwitchActionFunc)(struct BgHakuginSwitch*, PlayState*);
typedef void (*BgHakuginSwitchUnkFunc)(struct BgHakuginSwitch*, PlayState*);

typedef struct BgHakuginSwitch {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgHakuginSwitchActionFunc actionFunc;
    /* 0x268 */ s16 unk_1B0;
    /* 0x26A */ s8 unk_1B2;
    /* 0x26C */ BgHakuginSwitchUnkFunc unk_1B4;
    /* 0x270 */ s16 csId;
    /* 0x272 */ s16 additionalCsId;
    /* 0x274 */ s16 curCsId;
    /* 0x276 */ s8 unk_1BE;
    /* 0x277 */ s8 unk_1BF;
    /* 0x278 */ s8 unk_1C0;
    /* 0x279 */ char unk_279[0xB];
    /* 0x284 */ void* model; // MM3D's
} BgHakuginSwitch;           // size = 0x288

typedef struct {
    /* 0x00 */ f32 unk_0;
    /* 0x04 */ f32 unk_4;
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ f32 unk_C;
    /* 0x10 */ void* unk_10;
    /* 0x14 */ u8 unk_14;
} BgHakuginSwitchStruct; // size = 0x18

extern BgHakuginSwitchStruct D_80B1688C[];

void func_80B15B74(BgHakuginSwitch* self, PlayState* play); // 0x383FA0
void func_80B15F88(BgHakuginSwitch* self, PlayState* play); // 0x3EB1FC
void func_80B16244(BgHakuginSwitch* self, PlayState* play); // 0x4468B0
void FUN_0044692c(BgHakuginSwitch* self, PlayState* play);  // 0x44692C, mm's func_80B163C4
void func_80B16520(BgHakuginSwitch* self, PlayState* play); // 0x3C0E44

#ifdef __cplusplus
}
#endif

#endif
