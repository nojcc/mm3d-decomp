// A part an enemy leaves behind. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Part/z_en_part.h, as far as EnPart_Destroy reads it. The fields after the actor are
// MM3D's: mm's destroy is empty.
#ifndef MM3D_Z_EN_PART_H
#define MM3D_Z_EN_PART_H

#include "global.h"

typedef struct EnPart {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* unk_1F8; // freed with the actor
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x4];
    /* 0x28C */ s32* unk_28C; // only a word store through it is seen
    /* 0x290 */ u8 unk_290;   // an actor category, as FUN_0023a764 takes it
} EnPart;

#endif
