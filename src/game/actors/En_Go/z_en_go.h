// A Goron. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Go/z_en_go.h, at MM3D's offsets,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GO_H
#define MM3D_Z_EN_GO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGo;

typedef void (*EnGoActionFunc)(struct EnGo*, PlayState*);

#define ENGO_GET_TYPE(thisx) (((thisx)->params & 0xF) & 0xFF)
#define ENGO_GET_SUBTYPE(thisx) ((((thisx)->params & 0x70) >> 4) & 0xFF)

#define ENGO_GRAVEYARD 4        // type
#define ENGO_GRAVEYARD_FROZEN 1 // subtype

#define ACTOR_OBJ_AQUA 0x144

#define ENGO_FLAG_HIT_BY_OTHER 0x1000 // of actionFlags
#define ENGO_DMGEFF_FIRE 2            // of colChkInfo.damageEffect

typedef struct EnGo {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x30C];
    /* 0x0504 */ EnGoActionFunc actionFunc;
    /* 0x0508 */ char unk_508[0x60];
    /* 0x0568 */ ColliderCylinder colliderCylinder;
    /* 0x05C0 */ char unk_5C0[0x854];
    /* 0x0E14 */ u16 actionFlags;
    /* 0x0E16 */ char unk_E16[0xA];
    /* 0x0E20 */ f32 iceBlockScale;
    /* 0x0E24 */ f32 iceBlockAlpha;
    /* 0x0E28 */ char unk_E28[0x7D8];
} EnGo; // size = 0x1600

void EnGo_Frozen(EnGo* self, PlayState* play);    // 0x51BA08
void EnGo_AwaitThaw(EnGo* self, PlayState* play); // 0x36C7C0
void EnGo_Thaw(EnGo* self, PlayState* play);      // 0x51C2D4
void FUN_0051c3c0(EnGo* self, PlayState* play);   // 0x51C3C0: the action after the thaw, where mm has EnGo_Idle
void FUN_00592398(EnGo* self, PlayState* play);   // 0x592398: called where mm calls EnGo_ChangeToShiveringAnimation
void FUN_00316bd0(EnGo* self);                    // 0x316BD0: called where mm calls EnGo_MakeSteam

#ifdef __cplusplus
}
#endif

#endif
