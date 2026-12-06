// A treasure chest. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Box/z_en_box.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOX_H
#define MM3D_Z_EN_BOX_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnBoxType {
    /*  0 */ ENBOX_TYPE_BIG,
    /*  1 */ ENBOX_TYPE_BIG_ROOM_CLEAR,
    /*  2 */ ENBOX_TYPE_BIG_ORNATE,
    /*  3 */ ENBOX_TYPE_BIG_SWITCH_FLAG_FALL,
    /*  4 */ ENBOX_TYPE_BIG_INVISIBLE,
    /*  5 */ ENBOX_TYPE_SMALL,
    /*  6 */ ENBOX_TYPE_SMALL_INVISIBLE,
    /*  7 */ ENBOX_TYPE_SMALL_ROOM_CLEAR,
    /*  8 */ ENBOX_TYPE_SMALL_SWITCH_FLAG_FALL,
    /*  9 */ ENBOX_TYPE_BIG_SONG_ZELDAS_LULLABY,
    /* 10 */ ENBOX_TYPE_BIG_SONG_SUNS,
    /* 11 */ ENBOX_TYPE_BIG_SWITCH_FLAG,
    /* 12 */ ENBOX_TYPE_SMALL_SWITCH_FLAG
} EnBoxType;

typedef struct EnBox {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x1DD];
    /* 0x3E9 */ u8 type; // EnBoxType
} EnBox;

#ifdef __cplusplus
}
#endif

#endif
