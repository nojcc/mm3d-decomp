// A shutter in Ikana Castle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKANA_SHUTTER_H
#define MM3D_Z_BG_IKANA_SHUTTER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaShutter;

#define BGIKANASHUTTER_GET_SWITCH_FLAG(thisx) (((thisx)->params) & 0x7F)
#define BGIKANASHUTTER_GET_100(thisx) (((thisx)->params >> 8) & 1)

typedef void (*BgIkanaShutterActionFunc)(struct BgIkanaShutter*, PlayState*);

typedef struct BgIkanaShutter {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgIkanaShutterActionFunc actionFunc;
    /* 0x210 */ void* model; // MM3D's: func_003B9C2C's model
} BgIkanaShutter;

void func_80BD5B60(BgIkanaShutter* self, PlayState* play);            // 0x3C0BB4
void BgIkanaShutter_DoNothing(BgIkanaShutter* self, PlayState* play); // 0x2D10BC
void func_80BD5910(BgIkanaShutter* self, PlayState* play);            // 0x342F70
void func_80BD5BD8(BgIkanaShutter* self, PlayState* play);            // 0x343698
void func_80BD5A18(BgIkanaShutter* self, PlayState* play);            // 0x384350
void func_80BD5844(BgIkanaShutter* self, PlayState* play);            // 0x2D08D0
void func_80BD5894(BgIkanaShutter* self, PlayState* play);            // 0x3C0118
void func_80BD59C4(BgIkanaShutter* self, PlayState* play);            // 0x2D0960
void func_80BD5B04(BgIkanaShutter* self, PlayState* play);            // 0x2D1084
void BgIkanaShutter_Init(Actor* thisx, PlayState* play);              // 0x4C7E9C

extern InitChainEntry sBgIkanaShutterInitChain[]; // 0x65D8CC

static inline bool BgIkanaShutter_AllSwitchesPressed(BgIkanaShutter* self, PlayState* play) {
    return Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor)) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 1) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 2) &&
           Flags_GetSwitch(play, BGIKANASHUTTER_GET_SWITCH_FLAG(&self->dyna.actor) + 3);
}

static inline void BgIkanaShutter_SetupDoNothing(BgIkanaShutter* self) {
    self->actionFunc = BgIkanaShutter_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + -220.0f;
}

static inline void func_80BD599C(BgIkanaShutter* self) {
    self->actionFunc = func_80BD59C4;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 220.0f;
}

#ifdef __cplusplus
}
#endif

#endif
