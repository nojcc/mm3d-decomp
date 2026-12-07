// A carpenter at the Clock Town construction site. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAIKU2_H
#define MM3D_Z_EN_DAIKU2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Bom/z_en_bom.h"

struct EnDaiku2;

typedef void (*EnDaiku2ActionFunc)(struct EnDaiku2*, PlayState*);

typedef struct EnDaiku2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x978];
    /* 0xB70 */ EnDaiku2ActionFunc actionFunc;
    /* 0xB74 */ char unk_B74[0x20];
    /* 0xB94 */ s16 switchFlag;
    /* 0xB96 */ char unk_B96[0xE];
    /* 0xBA4 */ s16 unk_288; // mm's offset
    /* 0xBA6 */ s16 unk_28A; // mm's offset
} EnDaiku2;

extern u16 sEnDaiku2TextIds[]; // 0x00672DAC, mm's sTextIds

void func_80BE65B4(EnDaiku2* self, PlayState* play); // 0x30BB20
void func_80BE6D40(EnDaiku2* self, PlayState* play); // 0x2A4BFC
void func_80BE6EF0(EnDaiku2* self, PlayState* play); // 0x281900

#ifdef __cplusplus
}
#endif

#endif
