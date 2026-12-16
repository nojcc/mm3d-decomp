// The balance platforms in Great Bay Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_BALANCE_H
#define MM3D_Z_BG_DBLUE_BALANCE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDblueBalance;

typedef void (*BgDblueBalanceActionFunc)(struct BgDblueBalance*, PlayState*);

#define BGDBLUEBALANCE_GET_300(thisx) (((thisx)->params >> 8) & 3)

#define BGDBLUEBALANCE_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

#define BGDBLUEBALANCE_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgDblueBalance {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ struct BgDblueBalance* unk_15C; // mm's names, after their offsets there
    /* 0x210 */ struct BgDblueBalance* unk_160;
    /* 0x214 */ struct BgDblueBalance* unk_164;
    /* 0x218 */ BgDblueBalanceActionFunc actionFunc;
    /* 0x21C */ s32 isSwitchFlagSet2;
    /* 0x220 */ s32 isSwitchFlagSet;
    /* 0x224 */ char unk_224[0x4];
    /* 0x228 */ s16 unk_228; // mm's unk_178
    /* 0x22A */ s16 unk_17A;
    /* 0x22C */ char unk_22C[0x1];
    /* 0x22D */ s8 unk_17D;
    /* 0x22E */ s8 unk_17E; // mm's names, after their offsets there
    /* 0x22F */ s8 unk_17F;
    /* 0x230 */ s8 isSwitchPressed;
    /* 0x231 */ s8 isHeavySwitchPressed;
    /* 0x232 */ char unk_232[0x1];
    /* 0x233 */ u8 unk_183;
    /* 0x234 */ char unk_234[0x2];
    /* 0x236 */ s8 unk_186; // mm's names, after their offsets there
    /* 0x237 */ s8 unk_187;
    /* 0x238 */ char unk_238[0xA4];
    /* 0x2DC */ void* unk_2DC; // MM3D's models, func_003B9C2C's
    /* 0x2E0 */ void* unk_2E0;
    /* 0x2E4 */ void* unk_2E4[8]; // type 3's
} BgDblueBalance;

void func_80B833A8(BgDblueBalance* self);                  // 0x4C500C
void func_80B833C4(BgDblueBalance* self, PlayState* play); // 0x4180F0

#ifdef __cplusplus
}
#endif

#endif
