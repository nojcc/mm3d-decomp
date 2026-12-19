// The hungry Goron who gives Don Gero's Mask. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Geg/z_en_geg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GEG_H
#define MM3D_Z_EN_GEG_H

#include "global.h"
#include "z3Deff_tire_mark.h"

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
    /* 0xF44 */ char unk_F44[0x4];
    /* 0xF48 */ s16 csIdList[8];
    /* 0xF58 */ char unk_F58[0x2C];
    /* 0xF84 */ s16 unk_4D8; // mm's name, after its offset there
    /* 0xF86 */ char unk_F86[0x2];
    /* 0xF88 */ s32 unk_4DC; // mm's name, after its offset there: the tire mark effect's index
} EnGeg;

#define NA_SE_EN_GOLON_SIRLOIN_ROLL 0x100066B // SFX_FLAG folded in

extern Vec3f D_80BB4044[]; // 0x00676808, func_80BB3318's static waypoints

void func_80BB27D4(EnGeg* self, PlayState* play); // 0x547588
void func_80BB30B4(EnGeg* self, PlayState* play); // 0x2B7F70
void func_80BB3318(EnGeg* self, PlayState* play); // 0x245ABC

#ifdef __cplusplus
}
#endif

#endif
