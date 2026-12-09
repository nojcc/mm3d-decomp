// The Peahat and its larvae. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Peehat/z_en_peehat.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PEEHAT_H
#define MM3D_Z_EN_PEEHAT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPeehat;

typedef void (*EnPeehatActionFunc)(struct EnPeehat*, PlayState*);

#define PEEHAT_BODYPART_MAX 18
#define OBJECT_PH_LIMB_MAX 10

#define MASS_HEAVY 0xFE
#define TATL_HINT_ID_PEAHAT 0x48       // MM3D's hint id
#define TATL_HINT_ID_PEAHAT_LARVA 0x49 // MM3D's hint id

typedef struct EnPeehat {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[OBJECT_PH_LIMB_MAX];
    /* 0x48C */ SkelJoint morphTable[OBJECT_PH_LIMB_MAX];
    /* 0x694 */ void* model; // MM3D's: func_003B9C2C's
    /* 0x698 */ EnPeehatActionFunc actionFunc;
    /* 0x69C */ u8 unk_2AC;
    /* 0x69D */ s8 unk_2AD;
    /* 0x69E */ u8 drawDmgEffType;
    /* 0x69F */ char unk_69F[0x1];
    /* 0x6A0 */ s16 unk_2B0;
    /* 0x6A2 */ s16 unk_2B2;
    /* 0x6A4 */ s16 unk_2B4;
    /* 0x6A6 */ s16 unk_2B6;
    /* 0x6A8 */ f32 unk_2B8;
    /* 0x6AC */ f32 unk_2BC;
    /* 0x6B0 */ f32 unk_2C0;
    /* 0x6B4 */ f32 unk_2C4;
    /* 0x6B8 */ f32 drawDmgEffAlpha;
    /* 0x6BC */ f32 drawDmgEffScale;
    /* 0x6C0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x6C4 */ Vec3f unk_2D4[2];
    /* 0x6DC */ Vec3f bodyPartsPos[PEEHAT_BODYPART_MAX];
    /* 0x7B4 */ ColliderCylinder colliderCylinder;
    /* 0x80C */ ColliderSphere colliderSphere;
    /* 0x874 */ ColliderTris colliderTris;
    /* 0x894 */ ColliderTrisElement colliderTriElements[2];
} EnPeehat;

#define NA_SE_EN_PIHAT_SM_FLY 0x10005EC  // SFX_FLAG folded in
#define NA_SE_EN_EXTINCT 0x10004E0       // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_SM_DEAD 0x10005ED // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_UP 0x10005BC      // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_DAMAGE 0x10005BE  // SFX_FLAG folded in
#define NA_SE_EN_PIHAT_LAND 0x10005BF    // SFX_FLAG folded in

struct ColliderTrisInit;

extern InitChainEntry sEnPeehatInitChain[];        // 0x006802F8, mm's sInitChain
extern ColliderCylinderInit sEnPeehatCylinderInit; // 0x00680244, mm's sCylinderInit
extern ColliderSphereInit sEnPeehatSphereInit;     // 0x0068027C, mm's sSphereInit
extern struct ColliderTrisInit sEnPeehatTrisInit;  // 0x006802B4, mm's sTrisInit

#define OBJECT_PH_ANIM_000844 ((struct AnimationHeader*)3) // mm's object_ph_Anim_000844, an index
#define OBJECT_PH_ANIM_0009C4 ((struct AnimationHeader*)0) // mm's object_ph_Anim_0009C4, an index
#define OBJECT_PH_ANIM_000350 ((struct AnimationHeader*)1) // mm's object_ph_Anim_000350, an index
#define OBJECT_PH_ANIM_0005C4 2                            // mm's object_ph_Anim_0005C4, an index

// mm's per-frame step at 30 frames a second: x * 2 / 3, rounded half away from zero
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

void func_80897A94(EnPeehat* self, PlayState* play); // 0x2C658C
void func_80898338(EnPeehat* self, PlayState* play); // 0x252CB4
void func_808976DC(EnPeehat* self, PlayState* play); // 0x5735CC
void func_80898454(EnPeehat* self, PlayState* play); // 0x565688
void func_80897520(EnPeehat* self, PlayState* play); // 0x56D620
void func_80897648(EnPeehat* self);                  // 0x30CB14
void func_80897864(EnPeehat* self);                  // 0x2C2FFC
void func_80897910(EnPeehat* self, PlayState* play); // 0x53BF00
void func_80897D48(EnPeehat* self, PlayState* play); // 0x55C658
void func_80897F44(EnPeehat* self, PlayState* play); // 0x2C7540
void func_80898594(EnPeehat* self, PlayState* play); // 0x278E00

void func_80897258(PlayState* play, EnPeehat* self, Vec3f* arg2, f32 arg3, f32 arg4); // 0x387410

#ifdef __cplusplus
}
#endif

#endif
