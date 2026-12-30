// The sleeping Deku Scrub. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hidden_Nuts/z_en_hidden_nuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HIDDEN_NUTS_H
#define MM3D_Z_EN_HIDDEN_NUTS_H

#include "global.h"

struct EnHiddenNuts;

typedef void (*EnHiddenNutsActionFunc)(struct EnHiddenNuts*, PlayState*);

typedef struct EnHiddenNuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ EnHiddenNutsActionFunc actionFunc;
    /* 0x630 */ Path* path;
    /* 0x634 */ s16 unk_208;
    /* 0x636 */ char unk_636[0x2];
    /* 0x638 */ Vec3f unk_20C;
    /* 0x644 */ char unk_644[0x2];
    /* 0x646 */ s16 unk_21A; // mm's names, after their offsets there
    /* 0x648 */ char unk_648[0x4];
    /* 0x64C */ s32 animIndex;
    /* 0x650 */ s16 unk_224;
    /* 0x652 */ s16 csId;
    /* 0x654 */ f32 unk_228;
    /* 0x658 */ f32 animEndFrame;
    /* 0x65C */ char unk_65C[0x4];
    /* 0x660 */ ColliderCylinder collider;
} EnHiddenNuts; // size = 0x6B8, the profile's

#define ENHIDDENNUTS_ANIM_2 2
#define ENHIDDENNUTS_ANIM_3 3
#define ENHIDDENNUTS_ANIM_7 7

extern "C" {
void FUN_002f71f4(EnHiddenNuts* self, s32 animIndex);    // 0x2F71F4, mm's EnHiddenNuts_ChangeAnim
void func_80BDB7E8(EnHiddenNuts* self, PlayState* play); // 0x336A90
void func_80BDB8F4(EnHiddenNuts* self, PlayState* play); // 0x334CC8
void func_80BDB978(EnHiddenNuts* self, PlayState* play); // 0x37DD78
void FUN_00574028(EnHiddenNuts* self, PlayState* play);  // 0x574028, set where mm sets func_80BDBB48
void FUN_0049db5c(Actor* thisx, PlayState* play);        // 0x49DB5C, mm's EnHiddenNuts_Destroy
}

#endif
