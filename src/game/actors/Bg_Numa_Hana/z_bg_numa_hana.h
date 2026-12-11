// The Woodfall Temple's wooden flower. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Numa_Hana/z_bg_numa_hana.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_NUMA_HANA_H
#define MM3D_Z_BG_NUMA_HANA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgNumaHana;

typedef void (*BgNumaHanaActionFunc)(struct BgNumaHana*, PlayState*);

typedef struct BgNumaHana {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x100];
    /* 0x30C */ BgNumaHanaActionFunc actionFunc;
    /* 0x310 */ char unk_310[0xF0];
    /* 0x400 */ s16 petalRotZ;
    /* 0x402 */ s16 innerPetalRotZ;
    /* 0x404 */ s16 innerPetalAngularVelocityZ;
    /* 0x406 */ s16 settleRotZ;
    /* 0x408 */ s16 settleAngle;
    /* 0x40C */ f32 settleScale;
    /* 0x410 */ s16 outerPetalRotZ;
    /* 0x412 */ s16 outerPetalAngularVelocityZ;
    /* 0x414 */ s16 flowerAngularVelocity;
    /* 0x416 */ s16 transitionTimer;
} BgNumaHana;

#define NA_SE_EV_FLOWER_ROLLING 0x100034F // SFX_FLAG folded in

void BgNumaHana_UpdatePetalPosRots(BgNumaHana* self);           // 0x4EDCB0
void BgNumaHana_RaiseFlower(BgNumaHana* self, PlayState* play); // 0x57EDE0
void BgNumaHana_OpenedIdle(BgNumaHana* self, PlayState* play);  // 0x57EF60

#ifdef __cplusplus
}
#endif

#endif
