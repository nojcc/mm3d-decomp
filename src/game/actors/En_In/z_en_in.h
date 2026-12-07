// Gorman, the race manager at Gorman Track. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_In/z_en_in.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IN_H
#define MM3D_Z_EN_IN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIn;

typedef void (*EnInActionFunc)(struct EnIn*, PlayState*);

typedef struct EnIn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnInActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x35C];
    /* 0x558 */ Path* path;
    /* 0x55C */ s16 unk244; // mm's name, after its offset there
    /* 0x55E */ char unk_55E[0x9F6];
    /* 0xF54 */ s32 unkF54; // mm's unk48C
    /* 0xF58 */ char unk_F58[0x20];
    /* 0xF78 */ s32 unkF78; // mm's unk4B0
} EnIn;

void func_808F5A94(EnIn* self, PlayState* play); // 0x26F210
void func_808F5A34(EnIn* self, PlayState* play); // 0x521D4C

#ifdef __cplusplus
}
#endif

#endif
