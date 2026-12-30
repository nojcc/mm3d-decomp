// Wolfos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Wf/z_en_wf.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_EN_WF_H
#define MM3D_Z_EN_WF_H

#include "global.h"
#include "game/actors/Obj_Ice_Poly/z_obj_ice_poly.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWf;

typedef void (*EnWfActionFunc)(struct EnWf*, PlayState*);

#define WOLFOS_BODYPART_MAX 10

// MM3D's offsets.
typedef struct EnWf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x888];
    /* 0xB0C */ FaceAnimations faceAnims; // MM3D's
    /* 0xCFC */ EnWfActionFunc actionFunc;
    /* 0xD00 */ u8 eyeIndex;
    /* 0xD01 */ u8 unk_295; // mm's name, after its offset there
    /* 0xD02 */ u8 drawDmgEffType;
    /* 0xD03 */ char unk_D03[0x1];
    /* 0xD04 */ s16 unk_298; // mm's name, after its offset there
    /* 0xD06 */ s16 unk_29A; // mm's name, after its offset there
    /* 0xD08 */ s16 unk_29C; // mm's name, after its offset there
    /* 0xD0A */ s16 unk_29E; // mm's name, after its offset there
    /* 0xD0C */ s16 unk_2A0; // mm's name, after its offset there
    /* 0xD0E */ u16 unk_2A2; // mm's name, after its offset there
    /* 0xD10 */ f32 unk_2A4; // mm's name, after its offset there
    /* 0xD14 */ f32 unk_2A8; // mm's name, after its offset there
    /* 0xD18 */ f32 drawDmgEffAlpha;
    /* 0xD1C */ f32 drawDmgEffScale;
    /* 0xD20 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xD24 */ Vec3f bodyPartsPos[WOLFOS_BODYPART_MAX];
    /* 0xD9C */ ColliderJntSph collider1;
    /* 0xDBC */ char unk_DBC[0x140];
    /* 0xEFC */ ColliderCylinder collider2;
    /* 0xF54 */ ColliderCylinder collider3;
    /* 0xFAC */ ColliderCylinder unk_FAC; // MM3D's
    /* 0x1004 */ s32 unk_1004;            // MM3D's
} EnWf;

#define NA_SE_EN_WOLFOS_CRY 0x10004A6 // SFX_FLAG folded in

#define NA_SE_EN_WOLFOS_WALK 0x10004C2
#define NA_SE_EN_WOLFOS_ATTACK 0x10004A7
#define EN_WF_ANIM_WAIT ((struct AnimationHeader*)0)              // mm's gWolfosWaitAnim
#define EN_WF_ANIM_SLASH ((struct AnimationHeader*)7)             // mm's gWolfosSlashAnim
#define EN_WF_ANIM_REAR_UP_FALL_OVER ((struct AnimationHeader*)6) // mm's gWolfosRearUpFallOverAnim
#define EN_WF_ANIM_RUN ((struct AnimationHeader*)1)               // mm's gWolfosRunAnim
#define EN_WF_ANIM_SIDESTEP ((struct AnimationHeader*)2)          // mm's gWolfosSidestepAnim
#define EN_WF_ANIM_BACKFLIP ((struct AnimationHeader*)3)          // mm's gWolfosBackflipAnim
#define EN_WF_ANIM_BLOCK ((struct AnimationHeader*)4)             // mm's gWolfosBlockAnim

s32 func_8099408C(PlayState* play, EnWf* self);            // 0x52F9FC
s32 func_80990948(PlayState* play, EnWf* self, s16 arg2);  // 0x519FDC
void func_80990C6C(EnWf* self, PlayState* play, s32 arg2); // 0x2A249C
void func_80991738(EnWf* self);                            // 0x4440E0
void func_80990ED4(EnWf* self);                            // 0x41A374
void func_80992FD4(EnWf* self);                            // 0x413DF4
void func_80993018(EnWf* self, PlayState* play);           // 0x2FD95C
void func_80993194(EnWf* self, PlayState* play);           // 0x2FD3C8
void func_809933A0(EnWf* self, PlayState* play);           // 0x2C3768
void func_8099357C(EnWf* self, PlayState* play);           // 0x27B13C
void FUN_002f9fd4(EnWf* self, PlayState* play);            // 0x2F9FD4
void FUN_0030b5d0(EnWf* self);                             // 0x30B5D0, mm's func_80991200
void FUN_002f7d0c(EnWf* self, PlayState* play);            // 0x2F7D0C: mm's func_809922B4
void FUN_002a4a60(EnWf* self, PlayState* play);            // 0x2A4A60: mm's func_809928CC
void func_80991948(EnWf* self);                            // 0x3038A4
void func_80991438(EnWf* self);                            // 0x3BC160
void func_8099149C(EnWf* self, PlayState* play);           // 0x2A6310
void func_8099177C(EnWf* self, PlayState* play);           // 0x33B868
void func_80992A74(EnWf* self, PlayState* play);           // 0x414CC8
void func_80992B8C(EnWf* self, PlayState* play);           // 0x305CB4
void FUN_003796bc(EnWf* self, PlayState* play);            // 0x3796BC: mm's func_80990F50
void func_80991040(EnWf* self, PlayState* play);           // 0x26FBF0
void FUN_00553df0(EnWf* self, PlayState* play);            // 0x553DF0: mm's func_80992E0C
void func_80991280(EnWf* self, PlayState* play);           // 0x56B854
void func_809924EC(EnWf* self, PlayState* play);           // 0x277A90
void func_80992784(EnWf* self, PlayState* play);           // 0x2FE2C8
void FUN_002ff744(EnWf* self);                             // 0x2FF744, mm's func_80991C04
void FUN_0055b904(EnWf* self, PlayState* play);            // 0x55B904: mm's func_80991C80

// mm's EnWf_OverrideLimbDraw and EnWf_PostLimbDraw, with the limb's matrix
s32 FUN_002c11bc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);  // 0x2C11BC
void FUN_002c128c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2C128C
void EnWf_Draw(Actor* thisx, PlayState* play);                         // 0x36A658

static inline void func_8099223C(EnWf* self) {
    self->collider2.base.acFlags &= ~AC_ON;
    FUN_00515538(&self->skelAnime, EN_WF_ANIM_BACKFLIP, -3.0f);
    self->unk_2A0 = 0;
    self->actor.speed = -6.0f;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actionFunc = FUN_002f7d0c;
}

static inline void func_80990E4C(EnWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        func_80990C6C(self, play, 2);
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_WALK);
    }
}

static inline s32 func_80990EAC(EnWf* self) {
    ObjIcePoly* icePoly = (ObjIcePoly*)self->actor.child;

    if (icePoly->unk_148 < 200) {
        return true;
    }
    return false;
}

static inline void func_80993148(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    self->actor.speed = 0.0f;
    self->actionFunc = func_80993194;
}

static inline void func_80993350(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_RUN, -4.0f);
    Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_APPEAR);
    self->actionFunc = func_809933A0;
}

#ifdef __cplusplus
}
#endif

#endif
