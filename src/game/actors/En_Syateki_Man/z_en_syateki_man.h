// The Shooting Gallery Man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.h, as far as the code in this repository reads it.
#ifndef MM3D_Z_EN_SYATEKI_MAN_H
#define MM3D_Z_EN_SYATEKI_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SG_GAME_STATE_RUNNING 1 // the shooting game is in progress

#define SG_PATH_TYPE_GUAY 0

typedef struct EnSyatekiMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x90];
    /* 0x288 */ Path* path;
    /* 0x28C */ s32 octorokFlags;
    /* 0x290 */ char unk_290[0x822];
    /* 0xAB2 */ s16 shootingGameState;
    /* 0xAB4 */ union {
        s16 guayAppearTimer;
        s16 octorokState;
    };
    /* 0xAB6 */ char unk_AB6[0x6];
    /* 0xABC */ s16 guayFlags;
    /* 0xABE */ s16 wolfosFlags;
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
