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

typedef struct EnHorseLinkChild {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 action;    // MM3D's is a byte (mm's an s32)
    /* 0x1F9 */ u8 animIndex; // MM3D's is a byte (mm's an s32)
    /* 0x1FA */ char unk_1FA[0x12];
    /* 0x20C */ SkelAnime skelAnime; // mm's skin.skelAnime
    /* 0x294 */ char unk_294[0xC20];
    /* 0xEB4 */ s32 timer;
    /* 0xEB8 */ s32 isReturningHome;
} EnHorseLinkChild;

// This file's statics, by address (symbols/data.csv); MM3D's animations are indices.
extern struct AnimationHeader* sEnHorseLinkChildAnimations[OOT_CHILD_EPONA_ANIM_MAX]; // 0x00679638, mm's sAnimations
extern f32 sEnHorseLinkChildAnimPlaySpeeds[OOT_CHILD_EPONA_ANIM_MAX]; // 0x0067965C, mm's sAnimPlaySpeeds

f32 EnHorseLinkChild_GetAnimSpeed(EnHorseLinkChild* self);                  // 0x42765C
void EnHorseLinkChild_ActionFunc5(EnHorseLinkChild* self, PlayState* play); // 0x4F404C

#ifdef __cplusplus
}
#endif

#endif
