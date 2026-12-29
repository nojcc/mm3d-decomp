/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0017f85c (0x17F85C): frees the draw lists, texture samplers and models of the sky's object's two groups. Written
 * from the game's code; the two calls on a sampler are NOPs in the game (0x17F900, 0x17F9A0; symbols/removed.csv). */
#include "global.h"
#include "unk_198690.h"

extern "C" {

#ifdef NON_MATCHING
// About 25 words off.
void FUN_0017f85c(void* thisx) {
    Unk169AEC* self = (Unk169AEC*)thisx;
    void* mgr = FUN_001f19e8();
    u32 arena = FUN_001df8b8();

    for (u32 i = 0; i < 2; i++) {
        Unk169AECGroup* group = &self->groups[i];

        for (u32 j = 0; j < 4; j++) {
            Unk169AECGlow* entry = &group->glows[j];

            if (entry->unk_10 != NULL) {
                FUN_001b6574(arena, entry->unk_10);
                entry->unk_10 = NULL;
            }
            if (entry->unk_14 != NULL) {
                FUN_001b6574(arena, entry->unk_14);
                entry->unk_14 = NULL;
            }
            for (u32 k = 0; k < 2; k++) {
                if (entry->lists[k] != NULL) {
                    FUN_001c4514(entry->lists[k]);
                    FUN_001dace8(D_0072F7F0, entry->lists[k]);
                    entry->lists[k] = NULL;
                }
                if (entry->samplers[k] != NULL) {
                    RemovedCall(entry->samplers[k]);
                    FUN_001dace8(D_0072F7F0, entry->samplers[k]);
                    entry->samplers[k] = NULL;
                }
            }
        }
        for (u32 j = 0; j < 3; j++) {
            Unk169AECPart* entry = &group->parts[j];

            if (entry->model != NULL) {
                FUN_001ee4b4(mgr, entry->model);
                entry->model = NULL;
            }
            entry->unk_04 = 0;
            for (u32 k = 0; k < 3; k++) {
                if (entry->unk_18[k] != NULL) {
                    FUN_001b6574(arena, entry->unk_18[k]);
                    entry->unk_18[k] = NULL;
                }
                if (entry->lists[k] != NULL) {
                    FUN_001c4514(entry->lists[k]);
                    FUN_001dace8(D_0072F7F0, entry->lists[k]);
                    entry->lists[k] = NULL;
                }
                if (entry->samplers[k] != NULL) {
                    RemovedCall(entry->samplers[k]);
                    FUN_001dace8(D_0072F7F0, entry->samplers[k]);
                    entry->samplers[k] = NULL;
                }
            }
            if (entry->unk_00 != NULL) {
                FUN_001d7400(entry->unk_00);
                FUN_001dace8(D_0072F7F0, entry->unk_00);
                entry->unk_00 = NULL;
            }
        }
    }
}
#endif
}
