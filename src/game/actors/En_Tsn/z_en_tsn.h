// The fisherman and his seahorse actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tsn/z_en_tsn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TSN_H
#define MM3D_Z_EN_TSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTsn;

typedef void (*EnTsnActionFunc)(struct EnTsn*, PlayState*);

typedef struct EnTsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2D8];
    /* 0x4D0 */ EnTsnActionFunc actionFunc;
} EnTsn;

void EnTsn_Seahorse_Idle(EnTsn* self, PlayState* play); // 0x5843EC

#ifdef __cplusplus
}
#endif

#endif
