/* armcc 5.04 b82 matched TU. */
/* FUN_00141d58 (0x141D58): turns up to six texture combiner stages from OpenGL's enums into the GPU's numbers. The
 * first stage is on even when there is none to convert, and the others are then off, with source 15. Written from the
 * game's code. No assert string names the file, so the name is a placeholder. */
#include "grezzo/combiner_stages.h"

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
