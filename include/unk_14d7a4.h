// The two textured screen quads FUN_0014d7a4 makes, allocated at z_visfbuf.cpp line 109. mm's z_visfbuf has nothing
// like it, so the names are placeholders.
#ifndef MM3D_UNK_14D7A4_H
#define MM3D_UNK_14D7A4_H

#include "global.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "unk_79cec0.h"

// The texture combiner of a draw list's description. The fields are named from the GL values HomeSign_MakeQuad stores.
typedef struct Unk1F1A30Combiner {
    /* 0x00 */ u16 combineRgb;
    /* 0x02 */ u16 combineAlpha;
    /* 0x04 */ u16 scaleRgb;
    /* 0x06 */ u16 scaleAlpha;
    /* 0x08 */ u16 bufferRgb;
    /* 0x0A */ u16 bufferAlpha;
    /* 0x0C */ u16 sourceRgb[3];
    /* 0x12 */ u16 operandRgb[3];
    /* 0x18 */ u16 sourceAlpha[3];
    /* 0x1E */ u16 operandAlpha[3];
    /* 0x24 */ u16 unk_24;
} Unk1F1A30Combiner; // size = 0x26

// The first 0x118 bytes of a draw list's description (Unk79CEC0Desc), all that FUN_001f1a30 copies in.
typedef struct Unk1F1A30Desc {
    /* 0x000 */ const void* entries;
    /* 0x004 */ const void* unk_004;
    /* 0x008 */ const void* unk_008;
    /* 0x00C */ s32 entryCount;
    /* 0x010 */ const u16* indices;
    /* 0x014 */ s32 indexCount;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ u32 unk_01C;
    /* 0x020 */ s16 unk_020;
    /* 0x022 */ s16 unk_022;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ Unk1F1A30Combiner combiner;
    /* 0x04E */ char unk_04E[0xCA];
} Unk1F1A30Desc; // size = 0x118

typedef struct Unk14D7A4Quad {
    /* 0x000 */ Unk79CEC0 list;
    /* 0x204 */ Unk63C030* model;
    /* 0x208 */ Unk1F202C sampler;
    /* 0x234 */ void* texture;
} Unk14D7A4Quad; // size = 0x238

typedef struct Unk14D7A4Quad2 {
    /* 0x000 */ Unk79CEC0 list;
    /* 0x204 */ Unk63C030* model;
} Unk14D7A4Quad2; // size = 0x208

typedef struct Unk14D7A4 {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ Unk14D7A4Quad* quad;
    /* 0x10 */ Unk14D7A4Quad2* quad2;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
} Unk14D7A4; // size = 0x18

extern "C" {
Unk79CEC0* FUN_001f1a30(Unk79CEC0* self, const Unk1F1A30Desc* desc); // 0x1F1A30
extern const Unk1F1A30Desc D_00627480;
extern const Unk1F1A30Desc D_00627598;
extern const f32 D_006282A8[];
extern const u16 D_00627CA8[];
}

#endif
