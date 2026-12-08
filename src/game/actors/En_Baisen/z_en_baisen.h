// Viscen, the captain of the guard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Baisen/z_en_baisen.h, as far as the C in this repository reads it.
#ifndef MM3D_Z_EN_BAISEN_H
#define MM3D_Z_EN_BAISEN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnBaisen {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x738];
    /* 0x930 */ Actor* targetActor; // mm's 0x2A4; EnDt_FinishMeetingCutscene sets it
} EnBaisen;

#ifdef __cplusplus
}
#endif

#endif
