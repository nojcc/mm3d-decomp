// The Shooting Gallery Man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.h, as far as the code in this repository reads it.
#ifndef MM3D_Z_EN_SYATEKI_MAN_H
#define MM3D_Z_EN_SYATEKI_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnSyatekiMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x94];
    /* 0x28C */ s32 octorokFlags;
    /* 0x290 */ char unk_290[0x824];
    /* 0xAB4 */ s16 octorokState;
} EnSyatekiMan;

// The Octoroks' state in the Town Shooting Gallery. MM3D's SG_OCTO_STATE_INITIAL is mm's 70 times 1.5 (20 to 30
// frames a second), as EnSyatekiOkuta_Float compares it; mm's other values are not checked against MM3D.
typedef enum ShootingGalleryOctorokState {
    /* 105 */ SG_OCTO_STATE_INITIAL = 105 // mm's 70
} ShootingGalleryOctorokState;

#ifdef __cplusplus
}
#endif

#endif
