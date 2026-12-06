// Epona and the other horses. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse/z_en_horse.h, as far as the functions that read it need.
#ifndef MM3D_Z_EN_HORSE_H
#define MM3D_Z_EN_HORSE_H

#include "global.h"

#define ACTOR_EN_HORSE 0xD

#define ENHORSE_ACTION_INACTIVE 1

typedef struct EnHorse {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 action; // ENHORSE_ACTION_*: a byte here, where mm's is an s32
} EnHorse;

#endif
