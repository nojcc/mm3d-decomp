// The Deku Scrubs of the swamp shooting gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_EN_SYATEKI_DEKUNUTS_H
#define MM3D_Z_EN_SYATEKI_DEKUNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnSyatekiDekunuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x53A];
    /* 0x732 */ s16 waitTimer;
} EnSyatekiDekunuts;

void EnSyatekiDekunuts_SetupWaitForSignal(EnSyatekiDekunuts* self); // 0x4B118C

#ifdef __cplusplus
}
#endif

#endif
