// The Stalchild that gives hints. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HINT_SKB_H
#define MM3D_Z_EN_HINT_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHintSkb;

typedef void (*EnHintSkbActionFunc)(struct EnHintSkb*, PlayState*);

// mm's StalchildHintAnimation, sAnimationInfo's indices. MM3D's table has an entry 17 where mm has none
// (func_80C2077C changes to it where mm changes to STALCHILD_HINT_ANIM_STAND_UP_MORPH_8) and an entry 15
// (func_80C2016C's attack from FUN_0049ddd0).
#define STALCHILD_HINT_ANIM_WALK 0
#define STALCHILD_HINT_ANIM_ATTACK 2
#define STALCHILD_HINT_ANIM_STAGGER_MORPH_4 3
#define STALCHILD_HINT_ANIM_COLLAPSE 4
#define STALCHILD_HINT_ANIM_STAND_UP_MORPH_8 8
#define STALCHILD_HINT_ANIM_SALUTE 11

#define ENHINTSKB_BODYPART_MAX 14 // mm's enum EnHintSkbBodyPart

// The skeleton's index of gStalchildSitLaughAnim, which skelAnime.unk_3C.animation holds where mm holds the animation.
#define STALCHILD_ANIM_SIT_LAUGH 15
// The skeleton's index of gStalchildAttackAnim (func_80C2003C).
#define STALCHILD_ANIM_ATTACK 3

typedef struct EnHintSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElement[2];
    /* 0x2B8 */ SkelAnime skelAnime;
    /* 0x344 */ EnHintSkbActionFunc actionFunc;
    /* 0x348 */ Vec3f bodyPartsPos[ENHINTSKB_BODYPART_MAX];
    /* 0x3F0 */ f32 drawDmgEffAlpha;
    /* 0x3F4 */ f32 drawDmgEffScale;
    /* 0x3F8 */ s32 bodyPartsCount;
    /* 0x3FC */ SkelJoint jointTable[29];
    /* 0x9E0 */ SkelJoint morphTable[29];
    /* 0xFC4 */ char unk_FC4[0xC];
    /* 0xFD0 */ s16 unk_3DC; // mm's names, after their offsets there
    /* 0xFD2 */ s16 unk_3DE;
    /* 0xFD4 */ s16 unk_3E0;
    /* 0xFD6 */ s16 drawDmgEffTimer;
    /* 0xFD8 */ s16 unk_3E4;
    /* 0xFDA */ u16 unk_3E6;
    /* 0xFDC */ u8 unk_FDC; // mm's unk_3E8
    /* 0xFDD */ u8 drawDmgEffType;
    /* 0xFDE */ char unk_FDE[0x2];
    /* 0xFE0 */ Actor* unk_FE0; // FUN_004a27b4 keeps the actor it spawns for the body parts here (0x4A283C)
    /* 0xFE4 */ s32 unk_FE4;    // MM3D's own: func_80C2016C clears it as it starts the attack
} EnHintSkb;

// mm's sAnimationInfo in z_en_hint_skb.c.
extern AnimationInfo sEnHintSkbAnimationInfo[]; // 0x00678DB4

void func_80C1FE20(EnHintSkb* self, PlayState* play);                                 // 0x35CF38
void func_80C1FE80(EnHintSkb* self, PlayState* play);                                 // 0x35CF3C
void func_80C1FF88(EnHintSkb* self, PlayState* play);                                 // 0x3CF53C
void FUN_003cfa74(EnHintSkb* self, PlayState* play);                                  // 0x3CFA74
void FUN_0049ddd0(EnHintSkb* self, PlayState* play);                                  // 0x49DDD0
void func_80C2016C(EnHintSkb* self, PlayState* play);                                 // 0x4280C0
void func_80C204F0(EnHintSkb* self, PlayState* play);                                 // 0x35CEFC
void func_80C20334(EnHintSkb* self, PlayState* play);                                 // 0x3CF698
void func_80C20590(EnHintSkb* self, PlayState* play);                                 // 0x3CF900
void func_80C2069C(EnHintSkb* self, PlayState* play);                                 // 0x427F60
void func_80C2075C(EnHintSkb* self);                                                  // 0x4E2208
void func_80C2077C(EnHintSkb* self, PlayState* play);                                 // 0x47E9EC
void func_80C208D0(EnHintSkb* self, PlayState* play);                                 // 0x3FC070
void func_80C21468(EnHintSkb* self, PlayState* play);                                 // 0x4E9E94
void EnHintSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2BC4C8
void func_80C1FE30(EnHintSkb* self);                                                  // 0x45A218
void func_80C1FF30(EnHintSkb* self);                                                  // 0x49DD5C

static inline void func_80C1FE0C(EnHintSkb* self) {
    self->actionFunc = func_80C1FE20;
}

static inline s32 func_80C21414(EnHintSkb* self) {
    if (Actor_IsFacingPlayer(&self->actor, 0x11C7) && (self->actor.xzDistToPlayer < 60.0f)) {
        return true;
    }
    return false;
}

#ifdef __cplusplus
}
#endif

#endif
