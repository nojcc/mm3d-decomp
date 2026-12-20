// The wave of the Great Bay Turtle waking. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Kamejima_Wave/z_eff_kamejima_wave.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_KAMEJIMA_WAVE_H
#define MM3D_Z_EFF_KAMEJIMA_WAVE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EffKamejimaWave;

typedef void (*EffKamejimaWaveActionFunc)(struct EffKamejimaWave*, PlayState*);

// MM3D's offsets.
typedef struct EffKamejimaWave {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ f32 scaleOffset;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ EffKamejimaWaveActionFunc actionFunc;
    /* 0x204 */ struct Model* model; // MM3D's
} EffKamejimaWave;

void func_80BCEBC0(EffKamejimaWave* self, PlayState* play); // 0x25AFFC
void EffKamejimaWave_Draw(Actor* thisx, PlayState* play);   // 0x4E9868
void func_80BCEC6C(EffKamejimaWave* self, PlayState* play); // 0x58DEFC
void func_80BCED34(EffKamejimaWave* self, PlayState* play); // 0x2AA640
void func_80BCEDE0(EffKamejimaWave* self, PlayState* play); // 0x282044

#ifdef __cplusplus
}
#endif

#endif
