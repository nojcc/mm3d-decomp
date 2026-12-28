// Water drops and splashes (Gyorg's arena, the falling rocks of the Pirates' Fortress). From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, src/overlays/actors/ovl_En_Water_Effect/z_en_water_effect.h, as far as the functions in this
// directory read it.
#ifndef MM3D_Z_EN_WATER_EFFECT_H
#define MM3D_Z_EN_WATER_EFFECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnWaterEffectStruct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x04 */ Vec3f unk_04;
    /* 0x10 */ Vec3f unk_10;
    /* 0x1C */ Vec3f unk_1C;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u8 unk_2A;
    /* 0x2C */ Vec3f unk_2C;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s16 unk_3C;
} EnWaterEffectStruct; // size = 0x40

typedef struct EnWaterEffect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnWaterEffectStruct unk_144[25]; // mm's has 50
    /* 0x838 */ s16 unk_DC4;
    /* 0x83A */ s16 unk_DC6;
    /* 0x83C */ Vec3f unk_DC8[5];
    /* 0x878 */ char unk_E04[4];
    /* 0x87C */ f32 unk_E08[4];
    /* 0x88C */ f32 unk_E18[4];
    /* 0x89C */ char unk_E28[4];
    /* 0x8A0 */ f32 unk_E2C;
    /* 0x8A4 */ f32 unk_E30;
    /* 0x8A8 */ f32 unk_E34;
    /* 0x8AC */ f32 unk_E38;
    /* 0x8B0 */ void* unk_8B0; // MM3D's, as the rest: unk_8B0, unk_8B4 and unk_8B8 are models FUN_0020b8b8 releases
    /* 0x8B4 */ void* unk_8B4;
    /* 0x8B8 */ void* unk_8B8;
    /* 0x8BC */ void* unk_8BC[25]; // unk_8BC on are models func_0048E654 frees
    /* 0x920 */ void* unk_920;
    /* 0x924 */ void* unk_924;
    /* 0x928 */ void* unk_928;
} EnWaterEffect; // size = 0x92C

extern Vec3f sEnWaterEffectZeroVec; // 0x0079BA98, mm's sZeroVec

void func_80A599E8(EnWaterEffect* self, Vec3f* arg1, u8 arg2); // 0x2B4104
void func_80A5A534(Actor* thisx, PlayState* play);             // 0x434730
void FUN_004bd41c(Actor* thisx, PlayState* play);              // 0x4BD41C, mm's EnWaterEffect_Destroy

#ifdef __cplusplus
}
#endif

#endif
