// The Woodfall Temple's wooden flower. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Numa_Hana/z_bg_numa_hana.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_NUMA_HANA_H
#define MM3D_Z_BG_NUMA_HANA_H

#include "global.h"
#include "z_fireobj.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgNumaHana;

typedef enum {
    /* 0 */ BG_NUMA_HANA_TYPE_NORMAL,
    /* 1 */ BG_NUMA_HANA_TYPE_OPEN_FLOWER_COLLISION
} BgNumaHanaType;

typedef void (*BgNumaHanaActionFunc)(struct BgNumaHana*, PlayState*);

#define BG_NUMA_HANA_GET_TYPE(thisx) ((thisx)->params & 1)
#define BG_NUMA_HANA_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)

typedef struct BgNumaHana {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ FireObj fire;
    /* 0x2B4 */ ColliderCylinder torchCollider;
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
    /* 0x418 */ s32 unk_418;   // 1 to 3: what it does once its models are made (FUN_003eab38)
    /* 0x41C */ s32 unk_41C;   // its object's slot
    /* 0x420 */ void* unk_420; // MM3D's models
    /* 0x424 */ void* unk_424[6];
    /* 0x43C */ void* unk_43C[6];
    /* 0x454 */ void* unk_454;
} BgNumaHana;

#define NA_SE_EV_FLOWERPETAL_MOVE 0x100034D // SFX_FLAG folded in
#define NA_SE_EV_FLOWERPETAL_STOP 0x100034E
#define NA_SE_EV_FLOWER_ROLLING 0x100034F // SFX_FLAG folded in

void BgNumaHana_UnfoldInnerPetals(BgNumaHana* self, PlayState* play); // 0x57EB78
void BgNumaHana_UnfoldOuterPetals(BgNumaHana* self, PlayState* play); // 0x57EC9C
void BgNumaHana_ClosedIdle(BgNumaHana* self, PlayState* play);        // 0x58CC50
void BgNumaHana_UpdatePetalPosRots(BgNumaHana* self);                 // 0x4EDCB0
void BgNumaHana_RaiseFlower(BgNumaHana* self, PlayState* play);       // 0x57EDE0
void BgNumaHana_OpenedIdle(BgNumaHana* self, PlayState* play);        // 0x57EF60

static inline void BgNumaHana_UpdateSettleRotation(s16* settleRotZ, s16* settleAngle, f32* settleScale, f32 scaleStep) {
    *settleAngle += 0x21DB;
    Math_StepToF(settleScale, 0.0f, scaleStep);
    *settleRotZ += TRUNCF_BINANG(Math_SinS(*settleAngle) * *settleScale);
}

#ifdef __cplusplus
}
#endif

#endif
