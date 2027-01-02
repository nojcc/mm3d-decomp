// The Milk Bar's stage, lights and dishes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char07/z_dm_char07.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR07_H
#define MM3D_Z_DM_CHAR07_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar07;

// mm's types (params' low byte) and spotlights.
typedef enum {
    /* 0 */ DMCHAR07_STAGE,
    /* 1 */ DMCHAR07_CREDITS_STAGE,
    /* 2 */ DMCHAR07_SPOTLIGHTS,
    /* 3 */ DMCHAR07_DISHES
} DmChar07Type;

#define DMCHAR07_STAGE_RIGHT_SPOTLIGHT (1 << 0)   // Deku spotlight
#define DMCHAR07_UPSTAGE_RIGHT_SPOTLIGHT (1 << 1) // Goron spotlight
#define DMCHAR07_STAGE_CENTER_SPOTLIGHT (1 << 2)  // Human spotlight
#define DMCHAR07_UPSTAGE_LEFT_SPOTLIGHT (1 << 3)  // Zora spotlight
#define DMCHAR07_DOWNSTAGE_CENTER_SPOTLIGHT (1 << 4)

typedef void (*DmChar07ActionFunc)(struct DmChar07*, PlayState*);

typedef struct DmChar07 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x148];
    /* 0x354 */ DmChar07ActionFunc actionFunc;
    /* 0x358 */ char unk_358[0xD];
    /* 0x365 */ u8 spotlightFlags;
    /* 0x366 */ u8 isStage;
    /* 0x367 */ char unk_367[0x1];
    /* 0x368 */ struct Model* unk_368[5]; // the spotlights' models, in the order of their flags (FUN_0041e48c)
    /* 0x37C */ struct Model* unk_37C;    // the stage's
    /* 0x380 */ struct Model* unk_380;    // the credits stage's
    /* 0x384 */ struct Model* unk_384;    // the dishes'
} DmChar07;                               // size = 0x388

void FUN_0041e48c(Actor* thisx, PlayState* play); // 0x41E48C, mm's DmChar07_Draw
void FUN_0041e69c(Actor* thisx, PlayState* play); // 0x41E69C, mm's DmChar07_Update

#ifdef __cplusplus
}
#endif

#endif
