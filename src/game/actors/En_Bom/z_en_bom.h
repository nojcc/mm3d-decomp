// Bombs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Bom/z_en_bom.h, as far as it is
// used.
#ifndef MM3D_Z_EN_BOM_H
#define MM3D_Z_EN_BOM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOMB_TYPE_BODY 0
#define BOMB_EXPLOSIVE_TYPE_BOMB 0

typedef struct EnBom {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC8];
    /* 0x2C0 */ s16 timer;
    /* 0x2C2 */ char unk_2C2[0x7];
    /* 0x2C9 */ u8 isPowderKeg;
} EnBom;

#ifdef __cplusplus
}
#endif

#endif
