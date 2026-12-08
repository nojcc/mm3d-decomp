// The rotating room in Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_BG_IKANA_ROTARYROOM_H
#define MM3D_Z_BG_IKANA_ROTARYROOM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaRotaryroom;

typedef void (*BgIkanaRotaryroomActionFunc)(struct BgIkanaRotaryroom*, PlayState*);

#define BGIKANAROTARYROOM_GET_SWITCH_FLAG_1(thisx) (((thisx)->params >> 1) & 0x7F)

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, as far as it is read.
typedef struct {
    /* 0x00 */ Actor* unk_00;
    /* 0x04 */ char unk_04[0x30]; // mm's MtxF; MM3D's matrix is 3x4
} BgIkanaRotaryroomStruct1;       // size = 0x34

// The Elegy statue (EnTorch2) as far as the room reads it; mm's z_en_torch2.h, MM3D's offset.
typedef struct EnTorch2 {
    /* 0x000 */ char unk_000[0x250];
    /* 0x250 */ u8 state;
} EnTorch2;

typedef struct BgIkanaRotaryroom {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderJntSph collider;
    /* 0x22C */ ColliderJntSphElement colliderElements[2];
    /* 0x2CC */ char unk_2CC[0x4];
    /* 0x2D0 */ BgIkanaRotaryroomActionFunc unk_200; // mm's unk_200
    /* 0x2D4 */ BgIkanaRotaryroomStruct1 unk_204;    // mm's unk_204
    /* 0x308 */ BgIkanaRotaryroomStruct1 unk_248[2]; // mm's names, after their offsets there
    /* 0x370 */ BgIkanaRotaryroomStruct1 unk_2D0[4];
    /* 0x440 */ char unk_440[0x154];
    /* 0x594 */ s16 unk_584;
} BgIkanaRotaryroom;

void func_80B81A80(BgIkanaRotaryroom* self, PlayState* play); // 0x586C00
void func_80B819F0(BgIkanaRotaryroom* self, PlayState* play); // 0x341BC0
void func_80B80894(BgIkanaRotaryroom* self, PlayState* play); // 0x4D0DE0
void func_80B81BA0(BgIkanaRotaryroom* self, PlayState* play); // 0x541EA4
void func_80B818B4(BgIkanaRotaryroom* self);                  // 0x311B34
void func_80B818C8(BgIkanaRotaryroom* self, PlayState* play); // 0x583F90

#ifdef __cplusplus
}
#endif

#endif
