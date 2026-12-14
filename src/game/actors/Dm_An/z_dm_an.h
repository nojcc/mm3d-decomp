// Anju. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_An/z_dm_an.h, as far as the init reads it.
#ifndef MM3D_Z_DM_AN_H
#define MM3D_Z_DM_AN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmAn;

typedef void (*DmAnActionFunc)(struct DmAn*, PlayState*);

typedef struct DmAn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xAA0];
    /* 0xC98 */ DmAnActionFunc actionFunc;
    /* 0xC9C */ char unk_C9C[0x24];
    /* 0xCC0 */ s8 an4ObjectSlot;
    /* 0xCC1 */ s8 msmoObjectSlot;
} DmAn;

void DmAn_WaitForObject(DmAn* self, PlayState* play); // 0x51A878
void DmAn_Init(Actor* thisx, PlayState* play);        // 0x2D9378

#ifdef __cplusplus
}
#endif

#endif
