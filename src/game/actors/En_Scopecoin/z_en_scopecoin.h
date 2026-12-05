// The telescope's rupee actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Scopecoin/z_en_scopecoin.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SCOPECOIN_H
#define MM3D_Z_EN_SCOPECOIN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJMUPICT_GET_RUPEE_FLAG(thisx) (((thisx)->params & 0x7F0) >> 4)

typedef struct EnScopecoin {
    /* 0x000 */ Actor actor;
} EnScopecoin; // size = 0x1F8 (at least)

#ifdef __cplusplus
}
#endif

#endif
