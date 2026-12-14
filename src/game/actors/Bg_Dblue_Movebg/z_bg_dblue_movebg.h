// Great Bay Temple's waterwheels and switches. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DBLUE_MOVEBG_H
#define MM3D_Z_BG_DBLUE_MOVEBG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDblueMovebg;

typedef void (*BgDblueMovebgActionFunc)(struct BgDblueMovebg*, PlayState*);

// MM3D's offsets; mm's fields after actionFunc sit 0xB4 further on.
typedef struct BgDblueMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDblueMovebgActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x4];
    /* 0x214 */ void* opaDList;
    /* 0x218 */ char unk_218[0x4];
    /* 0x21C */ void* unk_21C; // room 0 copies this into opaDList; mm loads the gear-shaft display list
    /* 0x220 */ char unk_220[0x4];
    /* 0x224 */ s8 unk_170;
    /* 0x225 */ s8 unk_171;
    /* 0x226 */ u16 unk_172; // mm's name
    /* 0x228 */ char unk_228[0x4];
    /* 0x22C */ s32 unk_178;
    /* 0x230 */ char unk_230[0x2];
    /* 0x232 */ s16 unk_17E;
    /* 0x234 */ s16 unk_180; // mm's name, after its offset there
    /* 0x236 */ char unk_236[0x34];
    /* 0x26A */ s16 csIdList[2];
    /* 0x26E */ char unk_26E[0x2];
    /* 0x270 */ s32 unk_1BC;
    /* 0x274 */ s32 switchFlag;
    /* 0x278 */ char unk_278[0x8];
    /* 0x280 */ s16 unk_1CC;
    /* 0x282 */ s16 unk_1CE;
    /* 0x284 */ s16 unk_1D0; // mm's name, after its offset there
    /* 0x286 */ s16 csId;
    /* 0x288 */ char unk_288[0x1E0];
    /* 0x468 */ u8 unk_468;
} BgDblueMovebg;

s32 FUN_00411550(PlayState* play, s32 switchFlagBase, s32 arg2); // 0x411550
void func_80A2A1E0(BgDblueMovebg* self, PlayState* play);        // 0x252BA0
void func_80A2A688(BgDblueMovebg* self, PlayState* play);        // 0x2A8B58
void func_80A2A714(BgDblueMovebg* self, PlayState* play);        // 0x30559C
void func_80A2AAB8(BgDblueMovebg* self, PlayState* play);        // 0x3054C4
void BgDblueMovebg_Update(Actor* thisx, PlayState* play);        // 0x4D4B20

#ifdef __cplusplus
}
#endif

#endif
