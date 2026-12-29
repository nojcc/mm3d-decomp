// Cow actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Cow/z_en_cow.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_COW_H
#define MM3D_Z_EN_COW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COW_LIMB_HEAD 1 // MM3D's number
#define EN_COW_FLAG_PLAYER_HAS_APPROACHED (1 << 1)

struct EnCow;

typedef void (*EnCowActionFunc)(struct EnCow*, PlayState*);

typedef struct EnCow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB4];
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x338 */ char unk_338[0x74E - 0x2AC - sizeof(SkelAnime)];
    /* 0x74E */ u16 flags;
    /* 0x750 */ u16 animTimer;
    /* 0x752 */ u16 animCycle;
    /* 0x754 */ EnCowActionFunc actionFunc;
} EnCow;

void EnCow_TalkEnd(EnCow* self, PlayState* play);         // 0x2D1C14
void EnCow_GiveMilkEnd(EnCow* self, PlayState* play);     // 0x311C20
void EnCow_GiveMilk(EnCow* self, PlayState* play);        // 0x25E6F8
void EnCow_UpdateAnimation(EnCow* self, PlayState* play); // 0x387248
void EnCow_Talk(EnCow* self, PlayState* play);            // 0x575818

#ifdef __cplusplus
}
#endif

#endif
