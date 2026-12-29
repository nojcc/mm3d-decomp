// Gabora, the Mountain Smithy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kgy/z_en_kgy.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KGY_H
#define MM3D_Z_EN_KGY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Kbt/z_en_kbt.h"

#define ENKGY_GET_1F(thisx) ((thisx)->params & 0x1F)
#define ENKGY_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

// mm's EnKgyAnimation (z_en_kgy.c); MM3D's animations are the same indices.
typedef enum EnKgyAnimation {
    /* -1 */ ENKGY_ANIM_NONE = -1,
    /*  0 */ ENKGY_ANIM_0,
    /*  1 */ ENKGY_ANIM_1,
    /*  2 */ ENKGY_ANIM_2,
    /*  3 */ ENKGY_ANIM_3,
    /*  4 */ ENKGY_ANIM_4,
    /*  5 */ ENKGY_ANIM_5,
    /*  6 */ ENKGY_ANIM_6,
    /*  7 */ ENKGY_ANIM_7,
    /*  8 */ ENKGY_ANIM_8,
    /*  9 */ ENKGY_ANIM_9,
    /* 10 */ ENKGY_ANIM_MAX
} EnKgyAnimation;

struct EnKgy;

typedef void (*EnKgyActionFunc)(struct EnKgy*, PlayState*);

typedef struct EnKgy {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x828];
    /* 0xAAC */ u16 unk_29C;
    /* 0xAAE */ char unk_AAE[0x2];
    /* 0xAB0 */ EnKbt* zubora;
    /* 0xAB4 */ struct ObjIceblock* iceBlock;
    /* 0xAB8 */ Vec3f unk_2A8;
    /* 0xAC4 */ Vec3f unk_2B4;
    /* 0xAD0 */ char unk_AD0[0xC];
    /* 0xADC */ Vec3s headRot;
    /* 0xAE2 */ s16 animIndex;
    /* 0xAE4 */ s16 csIdList[6];
    /* 0xAF0 */ s16 csIdIndex;
    /* 0xAF2 */ char unk_AF2[0x2];
    /* 0xAF4 */ s16 unk_2E4; // the N64 game's name, after its offset there
    /* 0xAF6 */ s16 unk_2E6;
    /* 0xAF8 */ char unk_AF8[0x2];
    /* 0xAFA */ s16 getItemId; // mm's name
    /* 0xAFC */ char unk_AFC[0x20];
    /* 0xB1C */ EnKgyActionFunc actionFunc;
} EnKgy;

void func_80B41D64(EnKgy* self, PlayState* play);                                // 0x2CB434
void func_80B41CBC(EnKgy* self, PlayState* play);                                // 0x381524
void func_80B411DC(EnKgy* self, PlayState* play, s32 arg2);                      // 0x4AD87C
void func_80B41E18(EnKgy* self, PlayState* play);                                // 0x2CB58C
void func_80B41C30(EnKgy* self, PlayState* play);                                // 0x2CB410
void func_80B40EE8(EnKgy* self, PlayState* play);                                // 0x29D360
void EnKgy_ChangeAnim(EnKgy* self, s16 animIndex, u8 animMode, f32 morphFrames); // 0x3ED9A0
void func_80B413C8(EnKgy* self);                                                 // 0x46C190
void func_80B4163C(EnKgy* self, PlayState* play);                                // 0x3E4AF4
void func_80B417B8(EnKgy* self, PlayState* play);                                // 0x3EB17C
void func_80B418C4(EnKgy* self, PlayState* play);                                // 0x3BF618
void func_80B419B0(EnKgy* self, PlayState* play);                                // 0x3BF6F0
void func_80B41ACC(EnKgy* self, PlayState* play);                                // 0x3BDFFC
void func_80B42508(EnKgy* self, PlayState* play);                                // 0x30E314
void func_80B425A0(EnKgy* self, PlayState* play);                                // 0x2CC118
void func_80B42660(EnKgy* self, PlayState* play);                                // 0x3EA49C
void func_80B42714(EnKgy* self, PlayState* play);                                // 0x30E3B0
void func_80B427C8(EnKgy* self, PlayState* play);                                // 0x3835C0
void func_80B4296C(EnKgy* self, PlayState* play);                                // 0x3837E8
void func_80B42A8C(EnKgy* self, PlayState* play);                                // 0x2CFCE8
void func_80B42D28(EnKgy* self, PlayState* play);                                // 0x2D06F4
void EnKgy_Update(Actor* thisx, PlayState* play);                                // 0x39D194

#ifdef __cplusplus
}
#endif

#endif
