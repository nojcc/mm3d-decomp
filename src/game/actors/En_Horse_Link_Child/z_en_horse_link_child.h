// The young Epona. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse_Link_Child/z_en_horse_link_child.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_EN_HORSE_LINK_CHILD_H
#define MM3D_Z_EN_HORSE_LINK_CHILD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHorseLinkChild;

typedef void (*EnHorseLinkChildActionFunc)(struct EnHorseLinkChild*, PlayState*);

typedef enum {
    /* 0 */ OOT_CHILD_EPONA_ANIM_IDLE,   // head down + pawing
    /* 1 */ OOT_CHILD_EPONA_ANIM_WHINNY, // head shake
    /* 2 */ OOT_CHILD_EPONA_ANIM_WALK,   // slow
    /* 3 */ OOT_CHILD_EPONA_ANIM_TROT,   // mid
    /* 4 */ OOT_CHILD_EPONA_ANIM_GALLOP, // fast
    /* 5 */ OOT_CHILD_EPONA_ANIM_MAX
} OoTEponaAnimation;

typedef enum {
    /* 0 */ OOT_CHILD_EPONA_ACTION_0,            // unfinished
    /* 1 */ OOT_CHILD_EPONA_ACTION_GREET_PLAYER, // approaching
    /* 2 */ OOT_CHILD_EPONA_ACTION_WAIT_FOR_PLAYER,
    /* 3 */ OOT_CHILD_EPONA_ACTION_LONLON_IDLE,
    /* 4 */ OOT_CHILD_EPONA_ACTION_4,
    /* 5 */ OOT_CHILD_EPONA_ACTION_5,
    /* 6 */ OOT_CHILD_EPONA_ACTION_MAX
} OoTEponaAction;

#define OOT_CHILD_EPONA_LIMB_MAX 25
// The skeleton's animations, by index.
#define OOT_CHILD_EPONA_SKELANIM_GALLOP ((struct AnimationHeader*)2) // mm's gEponaGallopAnim, in EnHorseLinkChild_Init

typedef struct EnHorseLinkChild {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 action;    // MM3D's is a byte (mm's an s32)
    /* 0x1F9 */ u8 animIndex; // MM3D's is a byte (mm's an s32)
    /* 0x1FA */ char unk_1FA[0x12];
    /* 0x20C */ SkelAnime skelAnime; // mm's skin.skelAnime
    /* 0x294 */ char unk_294[0x8];
    /* 0x29C */ SkelJoint jointTable[OOT_CHILD_EPONA_LIMB_MAX];
    /* 0x7B0 */ SkelJoint morphTable[OOT_CHILD_EPONA_LIMB_MAX];
    /* 0xCC4 */ char unk_CC4[0x1F0];
    /* 0xEB4 */ s32 timer;
    /* 0xEB8 */ s32 isReturningHome;
    /* 0xEBC */ u8 eyeTexIndex; // MM3D's is a byte
    /* 0xEBD */ char unk_EBD[0x3];
    /* 0xEC0 */ s32 footstepCounter;
    /* 0xEC4 */ ColliderCylinder colldierCylinder;
    /* 0xF1C */ ColliderJntSph colliderJntSph;
    /* 0xF3C */ ColliderJntSphElement colliderJntSphElements[1];
} EnHorseLinkChild;

// This file's statics, by address (symbols/data.csv); MM3D's animations are indices.
extern struct AnimationHeader* sEnHorseLinkChildAnimations[OOT_CHILD_EPONA_ANIM_MAX]; // 0x00679638, mm's sAnimations
extern f32 sEnHorseLinkChildAnimPlaySpeeds[OOT_CHILD_EPONA_ANIM_MAX]; // 0x0067965C, mm's sAnimPlaySpeeds
extern InitChainEntry sEnHorseLinkChildInitChain[];                   // 0x00679620, mm's sInitChain
extern CollisionCheckInfoInit sEnHorseLinkChildColChkInfoInit;        // 0x00679628, mm's sColChkInfoInit
extern ColliderJntSphInit sEnHorseLinkChildJntSphInit;                // 0x0067964C, mm's sJntSphInit

f32 EnHorseLinkChild_GetAnimSpeed(EnHorseLinkChild* self);                    // 0x42765C
void EnHorseLinkChild_ActionFunc5(EnHorseLinkChild* self, PlayState* play);   // 0x4F404C
void EnHorseLinkChild_WaitForPlayer(EnHorseLinkChild* self, PlayState* play); // 0x4F4244

#ifdef __cplusplus
}
#endif

#endif
