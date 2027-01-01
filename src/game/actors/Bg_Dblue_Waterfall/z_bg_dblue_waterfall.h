// The Great Bay Temple's waterfall, frozen and thawed. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_WATERFALL_H
#define MM3D_Z_BG_DBLUE_WATERFALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDblueWaterfall;

typedef void (*BgDblueWaterfallActionFunc)(struct BgDblueWaterfall*, PlayState*);

typedef struct BgDblueWaterfall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ struct Model* unk_1F8;
    /* 0x1FC */ struct Model* unk_1FC;
    /* 0x200 */ ColliderCylinder collider; // mm's name
    /* 0x258 */ char unk_258[0x4];
    /* 0x25C */ BgDblueWaterfallActionFunc actionFunc;
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ s16 unk_19C; // mm's name, after its offset there
    /* 0x266 */ u8 unk_19E;  // likewise
    /* 0x267 */ u8 unk_19F;  // likewise
    /* 0x268 */ u8 unk_1A0;  // likewise
    /* 0x269 */ char unk_269[0x2];
    /* 0x26B */ s8 unk_1A3; // mm's name, after its offset there
    /* 0x26C */ s16 csId;
    /* 0x26E */ char unk_26E[0x6];
    /* 0x274 */ f32 unk_274;
} BgDblueWaterfall;

#define NA_SE_EV_FOUNTAIN 0x1000297

void func_80B84348(BgDblueWaterfall* self, PlayState* play, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                   s32 arg8);                                // 0x4ED360
void func_80B8484C(BgDblueWaterfall* self, PlayState* play); // 0x311A1C
void BgDblueWaterfall_Draw(Actor* thisx, PlayState* play);   // 0x4EFDFC
void FUN_004eff6c(Actor* thisx, PlayState* play);            // 0x4EFF6C

#define BGDBLUEWATERFALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define BGDBLUEWATERFALL_GET_100(thisx) (((thisx)->params >> 8) & 1)

void BgDblueWaterfall_Init(Actor* thisx, PlayState* play); // 0x4E0DCC
extern ColliderCylinderInit D_0065CAA0;                    // mm's sCylinderInit
extern InitChainEntry D_0065CAD8[];                        // mm's sInitChain
void func_80B84F20(BgDblueWaterfall* self, PlayState* play);
void FUN_005838b0(BgDblueWaterfall* self, PlayState* play); // 0x5838B0, mm's func_80B84928
void FUN_002882ac(BgDblueWaterfall* self, PlayState* play); // 0x2882AC

static inline s32 func_80B83D04(BgDblueWaterfall* self, PlayState* play) {
    s32 phi_v1;
    s32 sp18 = BGDBLUEWATERFALL_GET_100(&self->actor);

    if (Flags_GetSwitch(play, BGDBLUEWATERFALL_GET_SWITCH_FLAG(&self->actor))) {
        phi_v1 = true;
    } else {
        phi_v1 = false;
    }
    return phi_v1 ^ sp18;
}

#ifdef __cplusplus
}
#endif

#endif
