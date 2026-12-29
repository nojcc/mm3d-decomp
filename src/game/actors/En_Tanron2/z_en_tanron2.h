// One of Wart's eyeballs (Great Bay Temple). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tanron2/z_en_tanron2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TANRON2_H
#define MM3D_Z_EN_TANRON2_H

#include "global.h"
#include "game/actors/Boss_04/z_boss_04.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTanron2;

typedef void (*EnTanron2ActionFunc)(struct EnTanron2*, PlayState*);

typedef struct EnTanron2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* unk_1F8[82]; // MM3D's
    /* 0x340 */ Model* unk_340[82]; // MM3D's
    /* 0x488 */ EnTanron2ActionFunc actionFunc;
    /* 0x48C */ s16 unk_148; // mm's names, after their offsets there
    /* 0x48E */ s16 unk_14A;
    /* 0x490 */ s16 unk_14C;
    /* 0x492 */ s16 unk_14E;
    /* 0x494 */ s16 unk_150;
    /* 0x496 */ s16 unk_152;
    /* 0x498 */ s16 unk_154;
    /* 0x49A */ s16 unk_156;
    /* 0x49C */ u8 unk_158;
    /* 0x49D */ u8 unk_159;
    /* 0x49E */ u8 unk_15A;
    /* 0x49F */ u8 unk_15B;
    /* 0x4A0 */ f32 unk_15C;
    /* 0x4A4 */ f32 unk_160;
    /* 0x4A8 */ struct Boss04* boss; // MM3D's: the Boss04 that mm's file static D_80BB8450 holds
    /* 0x4AC */ void* unk_4AC;       // MM3D's: a model
    /* 0x4B0 */ ColliderCylinder collider1;
    /* 0x508 */ ColliderCylinder collider2;
} EnTanron2;

void EnTanron2_Init(Actor* thisx, PlayState* play);    // 0x402FD4
void FUN_00253c8c(EnTanron2* self, PlayState* play);   // 0x253C8C
void FUN_004eaf94(Actor* thisx, PlayState* play);      // 0x4EAF94
void EnTanron2_Destroy(Actor* thisx, PlayState* play); // 0x4032C8
void func_80BB69FC(EnTanron2* self, PlayState* play);  // 0x27D1FC
void func_80BB6BD8(EnTanron2* self, PlayState* play);  // 0x558D10
void func_80BB71C8(EnTanron2* self, PlayState* play);  // 0x24817C
void func_80BB7408(EnTanron2* self, PlayState* play);  // 0x279298

#define EVENTINF_INTRO_CS_WATCHED_WART 0x60

#ifdef __cplusplus
}
#endif

#endif
