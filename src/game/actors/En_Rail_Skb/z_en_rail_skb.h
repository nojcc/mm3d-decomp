// The Stalchildren of the Ikana Graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAIL_SKB_H
#define MM3D_Z_EN_RAIL_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRailSkb;

typedef void (*EnRailSkbActionFunc)(struct EnRailSkb*, PlayState*);

#define ENRAILSKB_GET_PATH_INDEX(thisx) (((thisx)->params >> 8) & 0xFF)
#define ENRAILSKB_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0xFF)

#define STALCHILD_LIMB_MAX 29     // mm has 20
#define ENRAILSKB_BODYPART_MAX 14 // mm's enum EnRailSkbBodyPart

#define ENRAILSKB_ANIM_0 0
#define ENRAILSKB_ANIM_1 1
#define ENRAILSKB_ANIM_2 2
#define ENRAILSKB_ANIM_3 3
#define ENRAILSKB_ANIM_11 11
#define ENRAILSKB_ANIM_12 12

typedef struct EnRailSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[2];
    /* 0x2B8 */ ZARInfo* zarInfo; // MM3D's: its object's archive
    /* 0x2BC */ SkelAnime skelAnime;
    /* 0x348 */ EnRailSkbActionFunc actionFunc;
    /* 0x34C */ DynaPolyActor* unk_22C; // mm's ObjHakaisi*
    /* 0x350 */ Vec3s* pathPoints;
    /* 0x354 */ Vec3f bodyPartsPos[ENRAILSKB_BODYPART_MAX];
    /* 0x3FC */ s32 bodyPartsCount;
    /* 0x400 */ s32 unk_2E0; // mm's names, after their offsets there
    /* 0x404 */ s32 unk_2E4;
    /* 0x408 */ s32 unk_2E8;
    /* 0x40C */ f32 drawDmgEffAlpha;
    /* 0x410 */ f32 drawDmgEffScale;
    /* 0x414 */ SkelJoint jointTable[STALCHILD_LIMB_MAX];
    /* 0x9F8 */ SkelJoint morphTable[STALCHILD_LIMB_MAX];
    /* 0xFDC */ char unk_FDC[0xC]; // mm's unk3E4
    /* 0xFE8 */ s16 drawDmgEffTimer;
    /* 0xFEA */ s16 unk_3F2;
    /* 0xFEC */ s16 unk_3F4;
    /* 0xFEE */ s16 unk_3F6;
    /* 0xFF0 */ s16 unk_3F8;
    /* 0xFF2 */ s16 unk_3FA;
    /* 0xFF4 */ s16 unk_3FC;
    /* 0xFF6 */ s16 unk_3FE;
    /* 0xFF8 */ u16 unk_400;
    /* 0xFFA */ u8 unk_402;
    /* 0xFFB */ u8 drawDmgEffType;
    /* 0xFFC */ Actor* unk_FFC; // FUN_004a27b4 keeps the actor it spawns for the body parts here (0x4A283C)
    /* 0x1000 */ s32 unk_1000;  // MM3D's own; func_80B71354 clears it
} EnRailSkb;

// mm's sAnimationInfo in z_en_rail_skb.c.
extern AnimationInfo sEnRailSkbAnimationInfo[]; // 0x0068221C

void EnRailSkb_Init(Actor* thisx, PlayState* play);             // 0x4308C0
void func_80B71314(EnRailSkb* self, PlayState* play);           // 0x3D4320
void func_80B714D8(EnRailSkb* self, PlayState* play);           // 0x364A58
void func_80B7123C(EnRailSkb* self, PlayState* play);           // 0x430C6C
void FUN_0045d368(EnRailSkb* self);                             // mm's func_80B70FA0; the game has two copies
void FUN_004e3b8c(EnRailSkb* self);                             // the other
void func_80B72430(EnRailSkb* self, PlayState* play, s32 arg2); // 0x4E3A40
void func_80B71A58(EnRailSkb* self, PlayState* play);           // 0x4CCA4C
void func_80B71BB8(EnRailSkb* self, PlayState* play);           // 0x481F74
void func_80B716A8(EnRailSkb* self, PlayState* play);           // 0x48222C
void func_80B70FF8(EnRailSkb* self, PlayState* play);           // 0x364AF0
void func_80B7114C(EnRailSkb* self, PlayState* play);           // 0x3D4340
void func_80B726B4(EnRailSkb* self, PlayState* play);           // 0x4EAAA8
void func_80B715AC(EnRailSkb* self, PlayState* play);           // 0x400A60
void func_80B71EA8(EnRailSkb* self, PlayState* play);           // 0x3D4444
s32 FUN_002f0a74(struct PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx);     // 0x2F0A74: the limb override
void EnRailSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2BD14C
void func_80B71954(EnRailSkb* self, PlayState* play);                                 // 0x4823C8
void FUN_00481db4(EnRailSkb* self, PlayState* play);                                  // 0x481DB4: mm's func_80B718C4
void EnRailSkb_Draw(Actor* thisx, PlayState* play);                                   // 0x48126C
void func_80B713A4(EnRailSkb* self, PlayState* play);                                 // 0x3D41D4
void func_80B717E0(EnRailSkb* self, PlayState* play);                                 // 0x400AE8
void FUN_004bb81c(EnRailSkb* self);                                                   // 0x4BB81C
void func_80B71DF0(EnRailSkb* self);                                                  // 0x4A36F8
void FUN_004e3a30(EnRailSkb* self);                                                   // 0x4E3A30, mm's func_80B718B0

typedef void (*EnRailSkbUnkFunc)(EnRailSkb*);
void FUN_004a3690(EnRailSkb* self, PlayState* play); // 0x4A3690, the on-frame half of mm's func_80B713A4

static inline void func_80B712FC(EnRailSkb* self) {
    self->unk_3F2 = 0;
    self->actionFunc = func_80B71314;
}

static inline void func_80B71488(EnRailSkb* self) {
    self->unk_402 |= 0x40;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->unk_2E0 != 0) {
        self->unk_2E4 = self->unk_2E0 - 1;
    } else {
        self->unk_2E4 = self->unk_2E8 - 1;
    }
    self->actionFunc = func_80B714D8;
}

static inline void func_80B70FA0(EnRailSkb* self) {
    self->unk_3F2 = 0;
    if (self->actionFunc != func_80B716A8) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    }
    self->actionFunc = func_80B70FF8;
}

#ifdef __cplusplus
}
#endif

#endif
