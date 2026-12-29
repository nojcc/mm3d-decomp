// An arrow (or a Deku bubble). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Arrow/z_en_arrow.h, as far as the arrow effects (Arrow_Fire) read it. MM3D's unk_260
// and unk_261 are at 0x510 and 0x511 (mm's 0x260 and 0x261).
#ifndef MM3D_Z_EN_ARROW_H
#define MM3D_Z_EN_ARROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnArrow;

typedef void (*EnArrowActionFunc)(struct EnArrow*, PlayState*);

// mm's ArrowType, as far as the action reads it.
#define ARROW_TYPE_NORMAL_LIT 0
#define ARROW_TYPE_NORMAL_HORSE 1
#define ARROW_TYPE_NORMAL 2
#define ARROW_TYPE_FIRE 3
#define ARROW_TYPE_ICE 4
#define ARROW_TYPE_LIGHT 5
#define ARROW_TYPE_SLINGSHOT 6
#define ARROW_TYPE_DEKU_BUBBLE 7
#define ARROW_TYPE_DEKU_NUT 8
#define ARROW_IS_ARROW(arrowType) ((arrowType) < ARROW_TYPE_SLINGSHOT)

// The actor's values at 0x00670030, which its functions read; what they are for is not known.
typedef struct EnArrowData {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[0xC];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} EnArrowData;
extern EnArrowData D_00670030;

typedef struct EnArrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x68];
    /* 0x2EC */ f32 unk_144; // mm's name (the bubble's), after its offset there
    /* 0x2F0 */ char unk_2F0[0x4];
    /* 0x2F4 */ u8 unk_148; // mm's name (the bubble's), after its offset there
    /* 0x2F5 */ u8 unk_2F5; // DmStk_ClockTower_IdleWithOcarina sets it on the bubble that hits
    /* 0x2F6 */ char unk_2F6[0x2];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ char unk_2FC[0x18];
    /* 0x314 */ AnimPlayer unk_314;
    /* 0x3B8 */ char unk_3B8[0x108];
    /* 0x4C0 */ Vec3f unk_228; // mm's name, after its offset there
    /* 0x4CC */ char unk_4CC[0x44];
    /* 0x510 */ u8 unk_260; // timer in OoT
    /* 0x511 */ u8 unk_261; // hitFlags in OoT
    /* 0x512 */ u8 unk_262; // mm's name, after its offset there
    /* 0x513 */ char unk_513[0x11];
    /* 0x524 */ EnArrowActionFunc actionFunc;
} EnArrow;

void FUN_001efc54(EnArrow* self, PlayState* play);  // 0x1EFC54
void func_8088A594(EnArrow* self, PlayState* play); // 0x257FC0
void FUN_002aca4c(EnArrow* self, PlayState* play);  // 0x2ACA4C
void FUN_0057efa4(EnArrow* self, PlayState* play);  // 0x57EFA4, where mm sets func_8088ACE0
void FUN_00334a68(PlayState* play);                 // 0x334A68
void FUN_0025a198(EnArrow* self, PlayState* play);  // 0x25A198, mm's func_8088B6B0
void FUN_002b42b4(EnArrow* self, PlayState* play);  // 0x2B42B4
void FUN_003184f4(EnArrow* self, PlayState* play);  // 0x3184F4, mm's func_8088AA98

#ifdef __cplusplus
}
#endif

#endif
