/* armcc 5.04 b82 matched TU. */
/* FUN_00141d58 (0x141D58): turns up to six texture combiner stages from OpenGL's enums into the GPU's numbers. The
 * first stage is on even when there is none to convert, and the others are then off, with source 15. Written from the
 * game's code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

#define COMBINER_STAGE_COUNT 6

// The members' order is read off the converters: FUN_00156e8c takes a source, FUN_00157a38 and FUN_00157b18 a color and
// an alpha operand, FUN_00157908 and FUN_001579a0 a color and an alpha combine mode, FUN_00156e64 a scale.
struct Unk141D58Src {
    /* 0x00 */ u16 combineRgb;
    /* 0x02 */ u16 combineAlpha;
    /* 0x04 */ u16 scaleRgb;
    /* 0x06 */ u16 scaleAlpha;
    /* 0x08 */ u16 unk_08; // FUN_00157b08 tests it and unk_0A against 0x8579
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 sourceRgb[3];
    /* 0x12 */ u16 operandRgb[3];
    /* 0x18 */ u16 sourceAlpha[3];
    /* 0x1E */ u16 operandAlpha[3];
    /* 0x24 */ char unk_24[0x4];
}; // size = 0x28

struct Unk141D58Stage {
    /* 0x00 */ u8 sourceRgb[3];
    /* 0x03 */ u8 sourceAlpha[3];
    /* 0x06 */ u8 operandRgb[3];
    /* 0x09 */ u8 operandAlpha[3];
    /* 0x0C */ u8 combineRgb;
    /* 0x0D */ u8 combineAlpha;
    /* 0x0E */ u8 scaleRgb;
    /* 0x0F */ u8 scaleAlpha;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 enabled;
    /* 0x13 */ u8 unk_13; // left alone when the stage is converted
}; // size = 0x14

extern "C" {

void FUN_00141d58(Unk141D58Stage* stages, s32 count, Unk141D58Src* src) {
    for (s32 i = 0; i < COMBINER_STAGE_COUNT; i++) {
        if (i < count) {
            stages[i].enabled = true;
            for (s32 j = 0; j < 3; j++) {
                stages[i].sourceRgb[j] = FUN_00156e8c(src->sourceRgb[j]);
                stages[i].sourceAlpha[j] = FUN_00156e8c(src->sourceAlpha[j]);
                stages[i].operandRgb[j] = FUN_00157a38(src->operandRgb[j]);
                stages[i].operandAlpha[j] = FUN_00157b18(src->operandAlpha[j]);
            }
            stages[i].combineRgb = FUN_00157908(src->combineRgb);
            stages[i].combineAlpha = FUN_001579a0(src->combineAlpha);
            stages[i].scaleRgb = FUN_00156e64(src->scaleRgb);
            stages[i].scaleAlpha = FUN_00156e64(src->scaleAlpha);
            stages[i].unk_10 = FUN_00157b08(src->unk_08);
            stages[i].unk_11 = FUN_00157b08(src->unk_0A);
            src++;
        } else {
            if (i == 0) {
                stages[i].enabled = true;
                for (s32 j = 0; j < 3; j++) {
                    stages[i].sourceRgb[j] = 0;
                    stages[i].sourceAlpha[j] = 0;
                    stages[i].operandRgb[j] = 0;
                    stages[i].operandAlpha[j] = 0;
                }
            } else {
                stages[i].enabled = false;
                for (s32 j = 0; j < 3; j++) {
                    stages[i].sourceRgb[j] = 15;
                    stages[i].sourceAlpha[j] = 15;
                    stages[i].operandRgb[j] = 0;
                    stages[i].operandAlpha[j] = 0;
                }
            }
            stages[i].combineRgb = 0;
            stages[i].combineAlpha = 0;
            stages[i].scaleRgb = 0;
            stages[i].scaleAlpha = 0;
            stages[i].unk_10 = 0;
            stages[i].unk_11 = 0;
            stages[i].unk_13 = 0;
        }
    }
}
}
