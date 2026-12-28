// The Great Bay Temple's water spouts. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hunsui/z_obj_hunsui.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_HUNSUI_H
#define MM3D_Z_OBJ_HUNSUI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHunsui;

typedef void (*ObjHunsuiActionFunc)(struct ObjHunsui*, PlayState*);

#define OBJHUNSUI_F000_5 5
#define OBJHUNSUI_F000_6 6

typedef struct ObjHunsui {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjHunsuiActionFunc actionFunc;
    /* 0x210 */ s16 unk_160; // mm's name, after its offset there
    /* 0x212 */ char unk_212[0x2];
    /* 0x214 */ s32 unk_164; // likewise
    /* 0x218 */ s32 switchFlag;
    /* 0x21C */ s8 unk_16C; // likewise
    /* 0x21D */ s8 unk_16D; // likewise
    /* 0x21E */ s8 unk_16E; // likewise
    /* 0x21F */ char unk_21F[0x1];
    /* 0x220 */ s16 csIdList[1];
    /* 0x222 */ u16 unk_172; // likewise
    /* 0x224 */ f32 unk_174; // likewise
    /* 0x228 */ f32 unk_178; // likewise
    /* 0x22C */ s16 csId;
    /* 0x22E */ char unk_22E[0x2];
    /* 0x230 */ s32 unk_180; // likewise
    /* 0x234 */ s16 unk_184; // likewise
    /* 0x236 */ s16 unk_186; // likewise
    /* 0x238 */ s16 unk_188; // likewise
    /* 0x23A */ s16 unk_18A; // likewise
    /* 0x23C */ s16 unk_18C; // likewise
    /* 0x23E */ char unk_23E[0x2];
    /* 0x240 */ f32 unk_190; // likewise
    /* 0x244 */ f32 unk_194; // likewise
    /* 0x248 */ f32 unk_198; // likewise
    /* 0x24C */ char unk_24C[0x1C];
    /* 0x268 */ void* model; // MM3D's
} ObjHunsui;

s32 FUN_004116ac(PlayState* play, s32 switchFlagBase, s32 arg2); // 0x4116AC, mm's func_80B9C450
void func_80B9C5E8(ObjHunsui* self, PlayState* play);            // 0x3B8CB8
void func_80B9CE64(ObjHunsui* self, PlayState* play);            // 0x2FDAE4
void func_80B9D0FC(ObjHunsui* self, PlayState* play);            // 0x4C4214
void func_80B9D120(ObjHunsui* self, PlayState* play);            // 0x41418C
void func_80B9D508(ObjHunsui* self, PlayState* play);            // 0x413E20

#ifdef __cplusplus
}
#endif

#endif
