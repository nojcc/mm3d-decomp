// The hungry Goron who gives Don Gero's Mask. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Geg/z_en_geg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GEG_H
#define MM3D_Z_EN_GEG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGeg;

typedef void (*EnGegActionFunc)(struct EnGeg*, PlayState*);

typedef struct EnGeg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA44];
    /* 0xC3C */ EnGegActionFunc actionFunc;
    /* 0xC40 */ char unk_C40[0x302];
    /* 0xF42 */ u16 unk_496; // mm's name, after its offset there
} EnGeg;

void func_80BB27D4(EnGeg* self, PlayState* play); // 0x547588
void func_80BB30B4(EnGeg* self, PlayState* play); // 0x2B7F70

#ifdef __cplusplus
}
#endif

#endif
