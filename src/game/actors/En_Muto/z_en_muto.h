// Mutoh, the carpenters' boss. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Muto/z_en_muto.h, as far as the C in this repository reads it.
#ifndef MM3D_Z_EN_MUTO_H
#define MM3D_Z_EN_MUTO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMuto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x948];
    /* 0xB40 */ Actor* targetActor; // mm's 0x288; EnDt_FinishMeetingCutscene sets it
} EnMuto;

#ifdef __cplusplus
}
#endif

#endif
