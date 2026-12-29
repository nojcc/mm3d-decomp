// The Like Like. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Rr/z_en_rr.h, as far as
// the functions in this directory read it. MM3D's Actor and ColliderCylinder are larger, so every field after the
// actor sits 0xCC bytes after mm's.
#ifndef MM3D_Z_EN_RR_H
#define MM3D_Z_EN_RR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRr;

typedef void (*EnRrActionFunc)(struct EnRr*, PlayState*);

typedef enum {
    /* 0 */ LIKE_LIKE_PARAM_0,
    /* 1 */ LIKE_LIKE_PARAM_1,
    /* 2 */ LIKE_LIKE_PARAM_2,
    /* 3 */ LIKE_LIKE_PARAM_3
} LikeLikeParam;

#define LIKE_LIKE_BODYPART_MAX 20

typedef struct EnRrStruct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ Vec3s unk_1A;
} EnRrStruct; // size = 0x20

typedef struct EnRr {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnRrActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider1;
    /* 0x254 */ ColliderCylinder collider2;
    /* 0x2AC */ u8 drawDmgEffType;
    /* 0x2AD */ s8 unk_1E1;
    /* 0x2AE */ u8 unk_1E2;
    /* 0x2B0 */ s16 unk_1E4;
    /* 0x2B2 */ s16 unk_1E6;
    /* 0x2B4 */ s16 unk_1E8;
    /* 0x2B6 */ s16 unk_1EA;
    /* 0x2B8 */ s16 unk_1EC;
    /* 0x2BA */ s16 unk_1EE;
    /* 0x2BC */ s16 unk_1F0;
    /* 0x2BE */ s16 unk_1F2;
    /* 0x2C0 */ s16 unk_1F4;
    /* 0x2C2 */ s16 unk_1F6;
    /* 0x2C4 */ s16 unk_1F8;
    /* 0x2C6 */ s16 unk_1FA;
    /* 0x2C8 */ s16 unk_1FC;
    /* 0x2CC */ f32 unk_200;
    /* 0x2D0 */ f32 unk_204;
    /* 0x2D4 */ f32 unk_208;
    /* 0x2D8 */ f32 unk_20C;
    /* 0x2DC */ f32 unk_210;
    /* 0x2E0 */ f32 unk_214;
    /* 0x2E4 */ f32 unk_218;
    /* 0x2E8 */ f32 drawDmgEffAlpha;
    /* 0x2EC */ f32 drawDmgEffScale;
    /* 0x2F0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x2F4 */ Vec3f unk_228;
    /* 0x300 */ Vec3f bodyPartsPos[LIKE_LIKE_BODYPART_MAX];
    /* 0x3F0 */ EnRrStruct unk_324[5];
} EnRr;

void func_808FA4F4(EnRr* self, PlayState* play); // 0x32F0B8
void FUN_003704d4(EnRr* self);                   // 0x3704D4, where mm calls func_808FA344
void func_808FB088(EnRr* self, PlayState* play); // 0x548128
void func_808FAF94(EnRr* self, PlayState* play); // 0x547F58
void func_808FB680(EnRr* self, PlayState* play); // 0x547ECC
void FUN_0051df80(EnRr* self, PlayState* play);  // 0x51DF80, mm's func_808FB710
void FUN_0052f4a8(EnRr* self, PlayState* play);  // 0x52F4A8, where mm sets func_808FB42C

#ifdef __cplusplus
}
#endif

#endif
