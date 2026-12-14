// A boss's Heart Container. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Item_B_Heart/z_item_b_heart.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_ITEM_B_HEART_H
#define MM3D_Z_ITEM_B_HEART_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    /*  0 */ BHEART_PARAM_NORMAL,    // Spawn Parameter for Normal Scale.
    /* 35 */ BHEART_PARAM_SMALL = 35 // Spawn Parameter for Small Scale.
} BHeartParam;

#define BHEART_SCALE_SMALL (0.1f)
#define BHEART_SCALE_NORMAL (1.0f)

#define BHEART_SCALE_MIN_COLLECTIBLE (0.5f) // baseScale <50% will disable collection

typedef struct ItemBHeart {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_144[0x20];
    /* 0x218 */ f32 variableScale;
    /* 0x21C */ f32 baseScale;
    /* 0x220 */ void* unk_220; // func_003B9C2C's, MM3D's
    /* 0x224 */ char unk_224[0x3C];
    /* 0x260 */ void* model; // oot3d's skelAnimModel
} ItemBHeart;

void FUN_00508664(Actor* thisx, PlayState* play); // 0x508664, oot3d's ItemBHeart_Draw

#ifdef __cplusplus
}
#endif

#endif
