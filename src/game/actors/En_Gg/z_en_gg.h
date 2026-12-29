// Darmani's ghost. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gg/z_en_gg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GG_H
#define MM3D_Z_EN_GG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGg;

typedef void (*EnGgActionFunc)(struct EnGg*, PlayState*);

typedef struct EnGg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA90];
    /* 0xC88 */ EnGgActionFunc actionFunc;
    /* 0xC8C */ char unk_C8C[0x1E];
    /* 0xCAA */ s16 animIndex;
    /* 0xCAC */ s16 unk_2E8; // mm's name, after its offset there
    /* 0xCAE */ char unk_CAE[0x1E];
    /* 0xCCC */ u8 unk_308; // mm's name, after its offset there
} EnGg;

typedef enum EnGgAnimation {
    /* 4 */ ENGG_ANIM_4 = 4
} EnGgAnimation;

void func_80B35250(EnGg* self);                  // 0x3221F0
void func_80B352A4(EnGg* self, PlayState* play); // 0x321FD4

#ifdef __cplusplus
}
#endif

#endif
