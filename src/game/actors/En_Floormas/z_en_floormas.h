// The Floormaster. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Floormas/z_en_floormas.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FLOORMAS_H
#define MM3D_Z_EN_FLOORMAS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFloormas;

typedef void (*EnFloormasActionFunc)(struct EnFloormas*, PlayState*);

typedef enum EnFloormasParam {
    /* 0x00 */ ENFLOORMAS_GET_7FFF_0,
    /* 0x10 */ ENFLOORMAS_GET_7FFF_10 = 0x10,
    /* 0x20 */ ENFLOORMAS_GET_7FFF_20 = 0x20,
    /* 0x40 */ ENFLOORMAS_GET_7FFF_40 = 0x40
} EnFloormasParam;

#define ENFLOORMAS_BODYPART_MAX 11

// mm's gFloormasterTurnAnim, as an index.
#define FLOORMAS_ANIM_TURN ((struct AnimationHeader*)3)
// mm's gWallmasterJumpAnim, as an index.
#define FLOORMAS_ANIM_JUMP ((struct AnimationHeader*)2)
// mm's gWallmasterHoverAnim, as an index.
#define FLOORMAS_ANIM_HOVER ((struct AnimationHeader*)9)
// mm's gFloormasterTapFingerAnim, as an index.
#define FLOORMAS_ANIM_TAP_FINGER ((struct AnimationHeader*)6)
// mm's gWallmasterIdleAnim, as an index.
#define FLOORMAS_ANIM_IDLE ((struct AnimationHeader*)10)
// mm's gWallmasterStandUpAnim, as an index.
#define FLOORMAS_ANIM_STAND_UP ((struct AnimationHeader*)11)
// mm's gWallmasterWalkAnim, as an index.
#define FLOORMAS_ANIM_WALK ((struct AnimationHeader*)7)
// The index func_808D1BCC plays. mm's uses the walk anim.
#define FLOORMAS_ANIM_8 ((struct AnimationHeader*)8)

typedef struct EnFloormas {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnFloormasActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x2];
    /* 0x28A */ s16 unk_18E; // mm's names, after their offsets there
    /* 0x28C */ s16 unk_190;
    /* 0x28E */ s16 unk_192;
    /* 0x290 */ s16 unk_194;
    /* 0x292 */ char unk_292[0x5B2];
    /* 0x844 */ f32 drawDmgEffAlpha;
    /* 0x848 */ f32 drawDmgEffScale;
    /* 0x84C */ f32 drawDmgEffFrozenSteamScale;
    /* 0x850 */ Vec3f bodyPartsPos[ENFLOORMAS_BODYPART_MAX];
    /* 0x8D4 */ ColliderCylinder collider;
} EnFloormas;

extern CollisionCheckInfoInit sEnFloormasColChkInfoInit; // 0x00675C90, mm's sColChkInfoInit
extern ColliderCylinderInit sEnFloormasCylinderInit;     // 0x00675C98, mm's sCylinderInit

void func_808D1740(EnFloormas* self);                  // 0x334C38
void func_808D17EC(EnFloormas* self, PlayState* play); // 0x24BF5C
void func_808D2AA8(EnFloormas* self, PlayState* play); // 0x2511D4
void func_808D2AF4(EnFloormas* self, PlayState* play); // 0x27ADB0
void func_808D24F0(EnFloormas* self, PlayState* play); // 0x27E8B0
void func_808D2040(EnFloormas* self, PlayState* play); // 0x55ADA0
void func_808D22C8(EnFloormas* self, PlayState* play); // 0x24E25C
void func_808D0D70(EnFloormas* self, PlayState* play); // 0x560A78
void func_808D0F80(EnFloormas* self, PlayState* play); // 0x24F134
void FUN_002c6870(EnFloormas* self, PlayState* play);  // 0x2C6870, mm's func_808D0F14
void func_808D0C58(EnFloormas* self, PlayState* play); // 0x33A884
void func_808D1458(EnFloormas* self, PlayState* play); // 0x2525C8
void func_808D1650(EnFloormas* self, PlayState* play); // 0x2742D8
void func_808D0CE4(EnFloormas* self);                  // 0x303C60
void func_808D108C(EnFloormas* self);                  // 0x30AB4C
void func_808D11BC(EnFloormas* self, PlayState* play); // 0x56A984
void FUN_00443f30(EnFloormas* self);                   // 0x443F30, mm's func_808D0C14; inlined in z_en_floormas.cpp
void func_808D1C1C(EnFloormas* self, PlayState* play); // 0x27C0A4
void func_808D1D6C(EnFloormas* self, PlayState* play); // 0x37A510
void func_808D0B50(EnFloormas* self, PlayState* play); // 0x56F5FC
void func_808D1F7C(EnFloormas* self, PlayState* play); // 0x555580
void FUN_004256c4(Actor* thisx, PlayState* play);      // 0x4256C4, mm's EnFloormas_Destroy

static inline void func_808D0C14(EnFloormas* self) {
    FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_STAND_UP, -3.0f);
    self->actionFunc = func_808D0C58;
}

void func_808D2764(EnFloormas* self, PlayState* play); // 0x37CE50

static inline void func_808D08D0(EnFloormas* self) {
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->collider.base.acFlags |= AC_HARD;
    self->collider.elem.acDmgInfo.dmgFlags &= ~0x8000;
    self->unk_190 = 60;
}

static inline void func_808D0908(EnFloormas* self) {
    self->collider.base.colMaterial = COL_MATERIAL_HIT0;
    self->collider.base.acFlags &= ~AC_HARD;
    self->collider.elem.acDmgInfo.dmgFlags |= 0x8000;
    self->unk_190 = 0;
}

#ifdef __cplusplus
}
#endif

#endif
