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
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x7BC];
    /* 0xA40 */ s32 unk_A40;
    /* 0xA44 */ ZARInfo* unk_A44; // the skeleton's archive while unk_D18 is unk_A40
    /* 0xA48 */ ZARInfo* unk_A48; // and while it is not
    /* 0xA4C */ char unk_A4C[0x1F0];
    /* 0xC3C */ EnGegActionFunc actionFunc;
    /* 0xC40 */ char unk_C40[0xC0];
    /* 0xD00 */ s16 unk_D00;
    /* 0xD02 */ char unk_D02[0x12];
    /* 0xD14 */ s16 unk_244; // mm's name, after its offset there
    /* 0xD16 */ char unk_D16[0x2];
    /* 0xD18 */ s32 unk_D18;
    /* 0xD1C */ char unk_D1C[0x226];
    /* 0xF42 */ u16 unk_496; // mm's name, after its offset there
    /* 0xF44 */ s16 csId;
    /* 0xF46 */ s16 nextCsId;
    /* 0xF48 */ s16 csIdList[8];
    /* 0xF58 */ s32 animIndex;
    /* 0xF5C */ char unk_F5C[0x28];
    /* 0xF84 */ s16 unk_4D8; // mm's name, after its offset there
    /* 0xF86 */ char unk_F86[0x2];
    /* 0xF88 */ s32 unk_4DC; // mm's name, after its offset there: the tire mark effect's index
} EnGeg;

#define NA_SE_EN_GOLON_SIRLOIN_ROLL 0x100066B // SFX_FLAG folded in

extern AnimationInfoS sEnGegAnimationInfo[]; // 0x006766D8, mm's sAnimationInfo
extern Vec3f D_80BB4044[];                   // 0x00676808, func_80BB3318's static waypoints

void EnGeg_ChangeAnim(EnGeg* self, PlayState* play); // 0x2B7E7C
void FUN_0052d584(EnGeg* self, PlayState* play);     // 0x52D584
void func_80BB27D4(EnGeg* self, PlayState* play);    // 0x547588
void func_80BB30B4(EnGeg* self, PlayState* play);    // 0x2B7F70
void func_80BB3318(EnGeg* self, PlayState* play);    // 0x245ABC
void FUN_00269540(EnGeg* self, PlayState* play);     // 0x269540, mm's func_80BB2A54
void FUN_002695e4(EnGeg* self, PlayState* play);     // 0x2695E4, mm's func_80BB2944
void FUN_005473d8(EnGeg* self, PlayState* play);     // 0x5473D8, mm's func_80BB2520
void FUN_005476dc(EnGeg* self, PlayState* play);     // 0x5476DC, where mm sets func_80BB347C
void FUN_00299a50(EnGeg* self, PlayState* play);     // 0x299A50, where mm sets func_80BB31B8
u16 FUN_003da920(EnGeg* self);                       // 0x3DA920, where mm calls func_80BB16D0

#ifdef __cplusplus
}
#endif

#endif
