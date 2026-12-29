// Honey and Darling’s targets. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FU_MATO_H
#define MM3D_Z_EN_FU_MATO_H

#include "global.h"
#include "game/actors/En_Fu/z_en_fu.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFuMato;

typedef void (*EnFuMatoActionFunc)(struct EnFuMato*, PlayState*);

typedef struct EnFuMato {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnFuMatoActionFunc actionFunc;
    /* 0x210 */ ColliderSphere collider;
    /* 0x278 */ char unk_278[0x138];
    /* 0x3B0 */ void* model;
    /* 0x3B4 */ void* models[6];
    /* 0x3CC */ s32 unk_3CC;    // mm's unk_2F0, the path index
    /* 0x3D0 */ s32 unk_3D0;    // mm's unk_2F4, the path count
    /* 0x3D4 */ Vec3s* unk_3D4; // mm's unk_2F8, the path points
    /* 0x3D8 */ Vec3s unk_2FC;  // mm's unk_2FC, the spin
    /* 0x3DE */ s16 unk_302;    // mm's name, after its offset there
    /* 0x3E0 */ s16 unk_304;    // mm's name, after its offset there
    /* 0x3E2 */ char unk_3E2[0x6];
} EnFuMato;

extern const s32 sEnFuMatoModelIndices[];      // 0x00624818
extern ColliderSphereInit sEnFuMatoSphereInit; // 0x006761C0, mm's sSphereInit

void EnFuMato_Init(Actor* thisx, PlayState* play);   // 0x3FA8CC
void func_80ACE4B4(EnFuMato* self);                  // 0x425D74
void func_80ACE4C8(EnFuMato* self, PlayState* play); // 0x320B38
void func_80ACE51C(EnFuMato* self, PlayState* play); // 0x425C64
void func_80ACE718(EnFuMato* self, PlayState* play); // 0x320A30

#ifdef __cplusplus
}
#endif

#endif
