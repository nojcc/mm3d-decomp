// The Deku Princess. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dnp/z_en_dnp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNP_H
#define MM3D_Z_EN_DNP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnDnp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD14];
    /* 0xF0C */ u16 unk_F0C; // mm's unk_322
} EnDnp;

#ifdef __cplusplus
}
#endif

#endif
