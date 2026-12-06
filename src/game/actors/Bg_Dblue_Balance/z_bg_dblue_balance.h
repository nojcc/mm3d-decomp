// The balance platforms in Great Bay Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_BALANCE_H
#define MM3D_Z_BG_DBLUE_BALANCE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BGDBLUEBALANCE_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgDblueBalance {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x1C];
    /* 0x228 */ s16 unk_228; // mm's unk_178
    /* 0x22A */ char unk_22A[0x6];
    /* 0x230 */ s8 isSwitchPressed;
    /* 0x231 */ s8 isHeavySwitchPressed;
} BgDblueBalance;

void func_80B833A8(BgDblueBalance* self); // 0x4C500C

#ifdef __cplusplus
}
#endif

#endif
