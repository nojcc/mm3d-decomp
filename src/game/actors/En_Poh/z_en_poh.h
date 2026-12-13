// The Poe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Poh/z_en_poh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_POH_H
#define MM3D_Z_EN_POH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoh;

typedef void (*EnPohActionFunc)(struct EnPoh*, PlayState*);

#define POE_LIMB_MAX 11    // MM3D's skeleton (EnPoh_Init); mm's has 21
#define POE_LIMB_LANTERN 9 // mm's 18
#define BODYPART_NONE -1

typedef enum EnPohBodyPart {
    /*  0 */ POE_BODYPART_LEFT_FOREARM,
    /*  1 */ POE_BODYPART_LEFT_UPPER_ARM,
    /*  2 */ POE_BODYPART_RIGHT_ARM_HAND,
    /*  3 */ POE_BODYPART_RIGHT_FOREARM,
    /*  4 */ POE_BODYPART_BOTTOM_CLOAK,
    /*  5 */ POE_BODYPART_TOP_CLOAK,
    /*  6 */ POE_BODYPART_6,
    /*  7 */ POE_BODYPART_7,
    /*  8 */ POE_BODYPART_8,
    /*  9 */ POE_BODYPART_9,
    /* 10 */ POE_BODYPART_MAX
} EnPohBodyPart;

#ifdef __cplusplus
// The lantern model's material animation at its +0x98, as EnPoh_Init drives it through its vtable (slots 4, 7
// and 8); not read further.
struct EnPohLanternAnim {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10(s32 arg0);
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C(f32 arg0);
    virtual void vfunc_20(s32 arg0);
};

struct EnPohLanternModel {
    /* 0x00 */ char unk_00[0x98];
    /* 0x98 */ EnPohLanternAnim* anim;
};
#else
struct EnPohLanternModel;
#endif

typedef struct EnPoh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x1];
    /* 0x281 */ u8 unk_281; // MM3D's own, cleared as the Poe flees
    /* 0x282 */ char unk_282[0x2];
    /* 0x284 */ void* model;                       // MM3D's: FUN_001f4fec's
    /* 0x288 */ struct EnPohLanternModel* lantern; // MM3D's: FUN_001f4fec's
    /* 0x28C */ EnPohActionFunc actionFunc;
    /* 0x290 */ s8 unk_18C;  // mm's name, after its offset there
    /* 0x291 */ s8 unk_18D;  // mm's name, after its offset there; an s8 in MM3D (func_80B2C9B8 reads it with ldrsb)
    /* 0x292 */ s16 unk_18E; // mm's name, after its offset there
    /* 0x294 */ s16 unk_190; // mm's name, after its offset there
    /* 0x296 */ s16 unk_192; // mm's name, after its offset there
    /* 0x298 */ u8 unk_194;  // mm's name, after its offset there
    /* 0x299 */ u8 unk_195;  // mm's name, after its offset there
    /* 0x29A */ u8 unk_196;  // mm's name, after its offset there
    /* 0x29B */ u8 unk_197;  // mm's name, after its offset there
    /* 0x29C */ u8 unk_198;  // mm's name, after its offset there
    /* 0x29D */ u8 unk_199;  // mm's name, after its offset there
    /* 0x29E */ u8 unk_19A;  // mm's name, after its offset there
    /* 0x29F */ u8 unk_19B;  // mm's name, after its offset there
    /* 0x2A0 */ SkelJoint jointTable[POE_LIMB_MAX];
    /* 0x4DC */ SkelJoint morphTable[POE_LIMB_MAX];
    /* 0x718 */ f32 drawDmgEffAlpha;
    /* 0x71C */ f32 drawDmgEffScale;
    /* 0x720 */ Vec3f bodyPartsPos[POE_BODYPART_MAX];
    /* 0x798 */ LightNode* lightNode;
    /* 0x79C */ LightInfo lightInfo;
    /* 0x7B4 */ ColliderCylinder colliderCylinder;
    /* 0x80C */ ColliderJntSph colliderSph;
    /* 0x82C */ ColliderJntSphElement colliderSphElements[1];
    /* 0x87C */ MtxF unk_3D8; // mm's name, after its offset there
} EnPoh;                      // size = 0x8AC

#define NA_SE_EN_STALKIDS_APPEAR 0x10004DB
#define NA_SE_EN_PO_KANTERA 0x10004D8
#define NA_SE_EN_PO_FLY 0x10004D9  // SFX_FLAG folded in
#define NA_SE_EN_PO_AWAY 0x10004DA // SFX_FLAG folded in
#ifndef NA_SE_EN_WIZ_DISAPPEAR
#define NA_SE_EN_WIZ_DISAPPEAR 0x10004DF
#endif
#define TATL_HINT_ID_POE 0x44
#define NA_SE_EN_PO_BIG_CRY 0x1000650 // SFX_FLAG folded in
#define NA_SE_EN_PO_LAUGH 0x1000554
#define NA_SE_EV_METAL_BOX_BOUND 0x1000336
#define OBJECT_PO 0x1C3

void func_80B2CB60(EnPoh* self);                   // 0x2C2E58
void func_80B2D7D4(EnPoh* self, PlayState* play);  // 0x2FA074
void func_80B2D980(EnPoh* self, PlayState* play);  // 0x26FD64
void func_80B2DB44(EnPoh* self, PlayState* play);  // 0x27B388
void func_80B2C9B8(EnPoh* self, PlayState* play);  // 0x2D34F4
void func_80B2CD64(EnPoh* self, PlayState* play);  // 0x24E768
void func_80B2D300(EnPoh* self, PlayState* play);  // 0x55409C
void func_80B2D140(EnPoh* self, PlayState* play);  // 0x25317C
void func_80B2DD2C(EnPoh* self, PlayState* play);  // 0x3BC750
void func_80B2F328(Actor* thisx, PlayState* play); // 0x4A347C
void func_80B2F37C(Actor* thisx, PlayState* play); // 0x4A3294
void func_80B2CBBC(EnPoh* self, PlayState* play);  // 0x53B360
void func_80B2E230(EnPoh* self, PlayState* play);  // 0x5642AC
void func_80B2E180(EnPoh* self, PlayState* play);  // 0x37FEBC
void func_80B2D6EC(EnPoh* self, PlayState* play);  // 0x2A82A0
void func_80B2CF28(EnPoh* self, PlayState* play);  // 0x27177C
void func_80B2CAA4(EnPoh* self, PlayState* play);  // 0x56BAF8
// func_80B2DDF8 and func_80B2E3F8: one function each, which the game shares with En_Bigpo (named for it there).
void EnBigpo_AdjustPoAlpha(struct EnPoh* self, s32 alphaDiff); // 0x2AF040, mm's func_80B2DDF8
void FUN_00380010(EnPoh* self, PlayState* play);               // 0x380010, mm's func_80B2E3F8

#ifdef __cplusplus
}
#endif

#endif
