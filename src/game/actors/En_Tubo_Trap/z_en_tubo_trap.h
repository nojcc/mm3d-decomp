// The flying pot. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tubo_Trap/z_en_tubo_trap.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TUBO_TRAP_H
#define MM3D_Z_EN_TUBO_TRAP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTuboTrap {
    /* 0x000 */ Actor actor;
} EnTuboTrap;

void EnTuboTrap_SpawnEffectsOnLand(EnTuboTrap* self, PlayState* play); // 0x2BEF20

#ifdef __cplusplus
}
#endif

#endif
