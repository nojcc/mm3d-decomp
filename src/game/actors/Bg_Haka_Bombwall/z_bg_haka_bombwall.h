// The bombable wall in the Ikana graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Haka_Bombwall/z_bg_haka_bombwall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKA_BOMBWALL_H
#define MM3D_Z_BG_HAKA_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakaBombwall;

typedef void (*BgHakaBombwallActionFunc)(struct BgHakaBombwall*, PlayState*);

#define BGHAKABOMBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgHakaBombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgHakaBombwallActionFunc actionFunc;
    /* 0x268 */ s8 csTimer;
    /* 0x26C */ void* model; // func_003B9C2C's
} BgHakaBombwall;

extern InitChainEntry sBgHakaBombwallInitChain[];        // 0x0065DC00, mm's sInitChain
extern ColliderCylinderInit sBgHakaBombwallCylinderInit; // 0x0065DBB8, mm's sCylinderInit

void* FUN_0048e800(Actor* actor, PlayState* play);             // 0x48E800: the actor's object, by objectSlot
struct CollisionHeader* FUN_0060a6f8(void* object, s32 index); // 0x60A6F8: an object's collision header
void func_80BD6274(BgHakaBombwall* self, PlayState* play);     // 0x5837B4
void BgHakaBombwall_Init(Actor* thisx, PlayState* play);       // 0x4C81F4

// The actor of the profile at 0x65CE8C (id 0x1E7, object_haka_obj): its Init, the init chain and cylinder it reads,
// and the action function it sets.
extern InitChainEntry D_0065CEEC[];
extern ColliderCylinderInit D_0065CEB4;
void FUN_004c7c94(Actor* thisx, PlayState* play);         // 0x4C7C94, mm's BgHakaBombwall_Init
void FUN_00583730(BgHakaBombwall* self, PlayState* play); // 0x583730

#ifdef __cplusplus
}
#endif

#endif
