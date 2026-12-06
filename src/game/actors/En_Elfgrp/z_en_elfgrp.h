// A group of Stray Fairies at a Fairy Fountain. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ELFGRP_H
#define MM3D_Z_EN_ELFGRP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ELFGRP_STATE_3 (1 << 3)

struct EnElfgrp;

typedef void (*EnElfgrpActionFunc)(struct EnElfgrp*, PlayState*);

typedef struct EnElfgrp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 timer;
    /* 0x1FA */ char unk_1FA[0x4];
    /* 0x1FE */ u16 stateFlags;
    /* 0x200 */ EnElfgrpActionFunc actionFunc;
} EnElfgrp;

void EnElfgrp_DoNothing(EnElfgrp* self, PlayState* play); // 0x58B968
void func_80A3A0F4(EnElfgrp* self, PlayState* play);      // 0x340124

#ifdef __cplusplus
}
#endif

#endif
