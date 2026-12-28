// Kaepora Gaebora, the owl. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Owl/z_en_owl.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OWL_H
#define MM3D_Z_EN_OWL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOwl;

typedef void (*EnOwlActionFunc)(struct EnOwl*, PlayState*);

typedef struct EnOwl {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x1228];
    /* 0x1420 */ EnOwlActionFunc actionFunc;
} EnOwl;

typedef enum EnOwlMessageChoice {
    /* 0 */ OWL_REPEAT,
    /* 1 */ OWL_OK
} EnOwlMessageChoice;

void func_8095AE00(EnOwl* self, PlayState* play); // 0x289178
void func_8095ABF0(EnOwl* self, PlayState* play); // 0x54509C
void func_8095B1E4(EnOwl* self, PlayState* play); // 0x2D32C0

#ifdef __cplusplus
}
#endif

#endif
