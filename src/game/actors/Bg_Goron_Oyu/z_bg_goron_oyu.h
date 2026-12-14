// The Goron Village hot spring water. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Goron_Oyu/z_bg_goron_oyu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_GORON_OYU_H
#define MM3D_Z_BG_GORON_OYU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgGoronOyu;

typedef void (*BgGoronOyuActionFunc)(struct BgGoronOyu*, PlayState*);

typedef struct BgGoronOyu {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgGoronOyuActionFunc actionFunc;
    /* 0x210 */ s32 unk_160; // mm's name, after its offset there
    /* 0x214 */ f32 unk_164; // likewise
    /* 0x218 */ Vec3f waterBoxPos;
    /* 0x224 */ f32 waterBoxXLength;
    /* 0x228 */ f32 waterBoxZLength;
    /* 0x22C */ s16 initCsId;
    /* 0x22E */ u16 unk_17E; // mm's name, after its offset there
} BgGoronOyu;

#define NA_SE_EV_WATER_LEVEL_DOWN 0x10002B4 // SFX_FLAG folded in

extern Vec3f D_80B40780; // 0x0076F624, func_80B40160's static sound position

void func_80B400C8(BgGoronOyu* self, PlayState* play); // 0x389B54
void func_80B40100(BgGoronOyu* self, PlayState* play); // 0x4B2C2C
void func_80B40160(BgGoronOyu* self, PlayState* play); // 0x3F0C50

#ifdef __cplusplus
}
#endif

#endif
