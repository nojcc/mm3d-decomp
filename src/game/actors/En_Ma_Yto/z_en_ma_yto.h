// Cremia actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA_YTO_H
#define MM3D_Z_EN_MA_YTO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMaYto {
    /* 0x000 */ Actor actor;
} EnMaYto; // size = 0x1F8 (at least)

s32 EnMaYto_TryFindRomani(EnMaYto* self, PlayState* play); // 0x4065DC
void EnMaYto_ChooseAction(EnMaYto* self, PlayState* play); // 0x4CDBA4
s32 EnMaYto_HasSpokenToPlayer(void);

#ifdef __cplusplus
}
#endif

#endif
