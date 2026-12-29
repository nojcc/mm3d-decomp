// Bushes and grass. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kusa/z_en_kusa.h, as far as the functions in this directory read it; its fields at
// MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_EN_KUSA_H
#define MM3D_Z_EN_KUSA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKusa;

typedef void (*EnKusaActionFunc)(struct EnKusa*, PlayState*);

#define KUSA_GET_TYPE(thisx) ((thisx)->params & 0x3)

// `ENKUSA_TYPE_BUSH` and `ENKUSA_TYPE_GRASS`
#define KUSA_GET_RAND_COLLECTIBLE_ID(thisx) (((thisx)->params >> 8) & 0xF)
#define KUSA_GET_PARAM_0C(thisx) (((thisx)->params >> 12) & 1)

// `ENKUSA_TYPE_GRASS_2`
#define KUSA_GET_COLLECTIBLE_ID(thisx) (((thisx)->params >> 8) & 0x7F)
#define KUSA_GET_PARAM_FC(thisx) (((thisx)->params >> 2) & 0x3F)

typedef enum {
    /* 0 */ ENKUSA_TYPE_BUSH,
    /* 1 */ ENKUSA_TYPE_REGROWING_GRASS,
    /* 2 */ ENKUSA_TYPE_GRASS,
    /* 3 */ ENKUSA_TYPE_GRASS_2
} EnKusaType;

typedef struct EnKusa {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnKusaActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ u8 timer;
    /* 0x255 */ s8 objectSlot;
    /* 0x256 */ s8 kusaMtxIdx;
    /* 0x257 */ u8 isCut;
    /* 0x258 */ u8 isInWater;
    /* 0x259 */ char unk_259[0x3];
    /* 0x25C */ s32 unk_25C; // MM3D's; EnKusa_Init zeroes it
    /* 0x260 */ s32 unk_260; // MM3D's; EnKusa_Init zeroes it
} EnKusa;                    // size = 0x264

void EnKusa_Sway(void);                                        // 0x2F50FC
void EnKusa_SpawnFragments(EnKusa* self, PlayState* play);     // 0x3E1620
void EnKusa_WaitObject(EnKusa* self, PlayState* play);         // 0x25F954
void EnKusa_WaitForInteract(EnKusa* self, PlayState* play);    // 0x527458
void EnKusa_LiftedUp(EnKusa* self, PlayState* play);           // 0x544668
void EnKusa_Fall(EnKusa* self, PlayState* play);               // 0x524768
void EnKusa_UprootedWaitRegrow(EnKusa* self, PlayState* play); // 0x544E4C
void EnKusa_CutWaitRegrow(EnKusa* self, PlayState* play);
void FUN_002602c0(EnKusa* self, PlayState* play);  // 0x2602C0, mm's EnKusa_DoNothing
void FUN_004e3214(Actor* thisx, PlayState* play);  // 0x4E3214, a draw
void EnKusa_Regrow(EnKusa* self, PlayState* play); // 0x5265F0

#ifdef __cplusplus
}
#endif

#endif
