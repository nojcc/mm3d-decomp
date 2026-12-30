// The Iron Knuckle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ik/z_en_ik.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IK_H
#define MM3D_Z_EN_IK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIk;

typedef void (*EnIkActionFunc)(struct EnIk*, PlayState*);

#define IRON_KNUCKLE_BODYPART_MAX 13

typedef struct EnIk {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_284[0xBF4];
    /* 0x0E78 */ EnIkActionFunc actionFunc;
    /* 0x0E7C */ u8 drawArmorFlags;
    /* 0x0E7D */ u8 drawDmgEffType;
    /* 0x0E7E */ s16 timer;
    /* 0x0E80 */ char unk_E80[0x4];
    /* 0x0E84 */ u8 unk_E84; // MM3D's; EnIk_SetupWalk and EnIk_CheckActions clear it
    /* 0x0E85 */ char unk_E85[0x1];
    /* 0x0E86 */ s16 unk_E86; // MM3D's; the yaw turned to while unk_E84 runs
    /* 0x0E88 */ s16 subCamId;
    /* 0x0E8A */ s16 invincibilityFrames;
    /* 0x0E8C */ char unk_E8C[0x4];
    /* 0x0E90 */ f32 drawDmgEffAlpha;
    /* 0x0E94 */ char unk_E94[0x8];
    /* 0x0E9C */ Vec3f bodyPartsPos[IRON_KNUCKLE_BODYPART_MAX];
    /* 0x0F38 */ ColliderCylinder colliderCylinder;
    /* 0x0F90 */ ColliderQuad colliderQuad;
    /* 0x1010 */ ColliderTris colliderTris;
} EnIk;

// mm's 0x3928, 0x3929, 0x39AE and 0x39B2 at the enemy bank's offset.
#define NA_SE_EN_IRONNACK_WALK 0x1000590
#define NA_SE_EN_IRONNACK_SWING_AXE 0x1000591
#define NA_SE_EN_IRONNACK_HIT_GND 0x1000616
#define NA_SE_EN_IRONNACK_PULLOUT 0x100061A
#define NA_SE_EN_TWINROBA_SHOOT_VOICE 0x1000747 // MM3D's id, with the flag folded in

void FUN_003e6080(EnIk* self, PlayState* play);           // 0x3E6080: mm's EnIk_PlayCutscene
void EnIk_ReactToAttack(EnIk* self, PlayState* play);     // 0x277988
void FUN_00553be0(EnIk* self, PlayState* play);           // 0x553BE0: mm's EnIk_Die
void FUN_0056b5e0(EnIk* self, PlayState* play);           // 0x56B5E0: mm's EnIk_Idle
void EnIk_Block(EnIk* self, PlayState* play);             // 0x2A4598
s32 EnIk_IsChangingAction(EnIk* self, PlayState* play);   // 0x376D88
void EnIk_CheckActions(EnIk* self, PlayState* play);      // 0x376E60
void EnIk_SetupWalk(EnIk* self);                          // 0x30CBF8
void EnIk_TakeOutAxe(EnIk* self, PlayState* play);        // 0x46C9E0
void EnIk_VerticalAttack(EnIk* self, PlayState* play);    // 0x3BC1AC
void FUN_00444140(EnIk* self, PlayState* play);           // 0x444140: mm's EnIk_EndHorizontalAttack
void FUN_003e92d0(EnIk* self, PlayState* play);           // 0x3E92D0
s32 FUN_00333f3c(EnIk* self);                             // 0x333F3C: mm's EnIk_ChooseAttack
void EnIk_RunTowardsPlayer(EnIk* self, PlayState* play);  // 0x53FDAC
void EnIk_WalkTowardsPlayer(EnIk* self, PlayState* play); // 0x57389C

#ifdef __cplusplus
}
#endif

#endif
