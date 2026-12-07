// The rising pillar in Snowhead Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Hakugin_Elvpole/z_bg_hakugin_elvpole.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKUGIN_ELVPOLE_H
#define MM3D_Z_BG_HAKUGIN_ELVPOLE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakuginElvpole;

typedef void (*BgHakuginElvpoleActionFunc)(struct BgHakuginElvpole*, PlayState*);

#define BGHAKUGINELVPOLE_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgHakuginElvpole {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ s16 unk_15C; // mm's offset
    /* 0x20E */ s16 unk_15E; // mm's offset
    /* 0x210 */ u16 unk_160; // mm's offset
    /* 0x214 */ BgHakuginElvpoleActionFunc actionFunc;
    /* 0x218 */ void* model; // func_003B9C2C's
} BgHakuginElvpole;

void func_80ABD92C(BgHakuginElvpole* self, PlayState* play); // 0x58DFD0
void BgHakuginElvpole_Init(Actor* thisx, PlayState* play);   // 0x4E0FE4

#ifdef __cplusplus
}
#endif

#endif
