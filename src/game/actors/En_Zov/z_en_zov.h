// Lulu, the Zora singer. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zov/z_en_zov.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOV_H
#define MM3D_Z_EN_ZOV_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnZov {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB74];
    /* 0xD6C */ Vec3f unk_D6C; // MM3D's own: the head pictograph's position, where mm passes actor.focus.pos
    /* 0xD78 */ char unk_D78[0x74];
    /* 0xDEC */ Vec3f unk_308; // mm's name, after its offset there; likewise below
    /* 0xDF8 */ Vec3f unk_314;
} EnZov;

s32 EnZov_ValidatePictograph(PlayState* play, Actor* thisx); // 0x260EB0

#ifdef __cplusplus
}
#endif

#endif
