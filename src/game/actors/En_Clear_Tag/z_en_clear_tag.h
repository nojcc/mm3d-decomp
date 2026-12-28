// Explosions, pops, splashes and light rays. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Clear_Tag/z_en_clear_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_CLEAR_TAG_H
#define MM3D_Z_EN_CLEAR_TAG_H

#include "global.h"
#include "grezzo/class_0063c740.h"
#include "unk_79cec0.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnClearTag {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x2D40];
    /* 0x2F38 */ Unk79CEC0* unk_2F38[6];
    /* 0x2F50 */ Unk1F202C* unk_2F50[6];
    /* 0x2F68 */ void* unk_2F68[6]; // given back with FUN_001b6574
    /* 0x2F80 */ void* unk_2F80;    // a model
} EnClearTag;                       // size = 0x2F84

void EnClearTag_Destroy(Actor* thisx, PlayState* play); // 0x455C3C

#ifdef __cplusplus
}
#endif

#endif
