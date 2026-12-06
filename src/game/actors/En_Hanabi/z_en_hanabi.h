// The fireworks actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HANABI_H
#define MM3D_Z_EN_HANABI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHanabi;

typedef void (*EnHanabiActionFunc)(struct EnHanabi*, PlayState*);

typedef struct EnHanabi {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x258C];
    /* 0x2784 */ EnHanabiActionFunc actionFunc;
} EnHanabi;

// mm's func_80B236C8 takes (this, play); MM3D's is passed a third argument, 0 here.
void func_80B236C8(EnHanabi* self, PlayState* play, s32 arg2); // 0x591AA4
void func_80B23894(EnHanabi* self, PlayState* play);           // 0x540F8C

#ifdef __cplusplus
}
#endif

#endif
