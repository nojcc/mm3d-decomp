// Captain Keeta. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bsb/z_en_bsb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BSB_H
#define MM3D_Z_EN_BSB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBsb;

typedef void (*EnBsbActionFunc)(struct EnBsb*, PlayState*);

#define ENBSB_BODYPART_MAX 17

#define ENBSB_ANIM_4 4
#define ENBSB_ANIM_13 13
#define ENBSB_ANIM_14 14
#define ENBSB_ANIM_15 15
#define ENBSB_ANIM_16 16
#define ENBSB_ANIM_17 17
#define ENBSB_ANIM_18 18
#define ENBSB_ANIM_19 19
#define ENBSB_ANIM_22 22
#define ENBSB_ANIM_23 23

typedef struct EnBsb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8E8];
    /* 0xB6C */ s32 unk_B6C; // frames FUN_003bba58 counts down before its talk
    /* 0xB70 */ EnBsbActionFunc actionFunc;
    /* 0xB74 */ char unk_B74[0x8];
    /* 0xB7C */ u8 playedSfx; // mm's
    /* 0xB7D */ char unk_B7D[0x3];
    /* 0xB80 */ s16 unk_0294;
    /* 0xB82 */ s16 cueId;
    /* 0xB84 */ char unk_B84[0xC];
    /* 0xB90 */ s32 unk_02A4;
    /* 0xB94 */ char unk_B94[6];
    /* 0xB9A */ u8 unk_02AE;
    /* 0xB9B */ char unk_B9B[1];
    /* 0xB9C */ s32 unk_02B0; // mm's name: the limb of a severed part, or 0
    /* 0xBA0 */ s16 unk_02B4; // mm's name
    /* 0xBA2 */ char unk_BA2[0x2];
    /* 0xBA4 */ s16 switchFlag1;
    /* 0xBA6 */ s16 switchFlag2;
    /* 0xBA8 */ char unk_BA8[0x4];
    /* 0xBAC */ f32 unk_02C0; // mm's name
    /* 0xBB0 */ f32 animEndFrame;
    /* 0xBB4 */ char unk_BB4[0x2];
    /* 0xBB6 */ s16 alpha;
    /* 0xBB8 */ s16 csId;
    /* 0xBBA */ char unk_BBA[0x8];
    /* 0xBC2 */ s16 unk_BC2; // the cutscene of FUN_003bba58's talk
    /* 0xBC4 */ s32 animIndex;
    /* 0xBC8 */ s32 unk_02DC; // mm's name; stored as a word
    /* 0xBCC */ char unk_BCC[0x18];
    /* 0xBE4 */ Vec3f unk_02F8; // mm's name
    /* 0xBF0 */ Vec3f unk_0304; // mm's name
    /* 0xBFC */ Vec3s unk_0310; // mm's names: the rotations added to two limbs and to a severed part
    /* 0xC02 */ Vec3s unk_0316;
    /* 0xC08 */ Vec3s unk_031C;
    /* 0xC0E */ s16 drawDmgEffTimer;
    /* 0xC10 */ s16 drawDmgEffType;
    /* 0xC12 */ char unk_C12[0x2];
    /* 0xC14 */ f32 drawDmgEffScale;
    /* 0xC18 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xC1C */ Vec3f bodyPartsPos[ENBSB_BODYPART_MAX];
    /* 0xCE8 */ char unk_CE8[0xB38];
    /* 0x1820 */ ColliderJntSph collider; // mm's
    /* 0x1840 */ char unk_1840[0x236];
    /* 0x1A76 */ s16 subCamId;
} EnBsb;

s32 EnBsb_OverrideLimbDrawOpa(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x29CEEC

// mm's EnBsb_ChangeAnim, with its -2.0f morph frames passed in.
void EnBsb_ChangeAnim(EnBsb* self, s32 animIndex, f32 morphFrames); // 0x2F62FC
void func_80C0B31C(PlayState* play, EnBsb* self, Vec3f* pos);       // 0x374A88
void func_80C0BFE8(EnBsb* self, PlayState* play);                   // 0x4AE9F0
void func_80C0C238(EnBsb* self, PlayState* play);                   // 0x37CC34
void FUN_003bba58(EnBsb* self, PlayState* play);                    // 0x3BBA58
void func_80C0C364(EnBsb* self, PlayState* play);                   // 0x3E5BC0
void func_80C0CB3C(EnBsb* self, PlayState* play);                   // 0x379AA4
void func_80C0CD04(EnBsb* self, PlayState* play);                   // 0x46C508
void func_80C0E178(EnBsb* self);                                    // 0x37C824
void func_80C0E1C0(EnBsb* self, PlayState* play);                   // 0x27ADB8
void func_80C0C86C(EnBsb* self);                                    // 0x46C5A0
void func_80C0C8EC(EnBsb* self, PlayState* play);                   // 0x379C44
void func_80C0D10C(EnBsb* self, PlayState* play);                   // 0x277D34
void func_80C0D27C(EnBsb* self, PlayState* play);                   // 0x2C6F5C
void func_80C0D384(EnBsb* self, PlayState* play);                   // 0x252068
s32 func_80C0E9CC(EnBsb* self, PlayState* play);                    // 0x2CCE2C
void func_80C0D9B4(EnBsb* self, PlayState* play);                   // 0x250E38

#define NA_SE_EN_KITA_BREAK 0x1000712             // SFX_FLAG folded in
#define NA_SE_SY_PIECE_OF_HEART 0x1000773         // MM3D's id
void FUN_0027aff4(EnBsb* self, PlayState* play);  // 0x27AFF4
void func_80C0CFDC(EnBsb* self, PlayState* play); // 0x27CFF8

#ifdef __cplusplus
}
#endif

#endif
