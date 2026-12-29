/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00161b7c (0x161B7C), the work of LayoutProject::FUN_00161b6c: frees a loaded layout project's parts, telling its
 * listener before and after. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063ab8c.h"

extern "C" {

#ifdef NON_MATCHING
// About 10 words off.
s32 FUN_00161b7c(LayoutProjectEntry* entry) {
    bool loaded = entry->state == 2;
    s32 i;

    if (entry->state == 0) {
        return false;
    }
    if (entry->unk_74 != NULL && loaded) {
        entry->unk_74->vfunc_0C(entry);
    }
    FUN_001de154(entry->unk_18);
    FUN_001de154(entry->unk_14);
    entry->unk_18 = NULL;
    entry->unk_14 = NULL;

    if (entry->unk_54 != NULL) {
        for (i = 0; i < entry->unk_50; i++) {
            entry->unk_54[i].FUN_00150298();
            entry->unk_54[i].~Unk63AB8CEntry();
        }
        FUN_001dace8(entry->heap, entry->unk_54);
        entry->unk_54 = NULL;
    }
    if (entry->unk_5C != NULL) {
        for (i = 0; i < entry->unk_58; i++) {
            if (entry->unk_5C[i] != NULL) {
                entry->unk_6C->vfunc_08(entry->unk_5C[i]);
                FUN_001dace8(entry->heap, entry->unk_5C[i]);
                entry->unk_5C[i] = NULL;
            }
        }
        FUN_001dace8(entry->heap, entry->unk_5C);
        entry->unk_5C = NULL;
    }

    FUN_001dace8(entry->heap, entry->unk_30);
    entry->unk_30 = NULL;
    entry->unk_34 = 0;
    entry->unk_38 = 0;
    entry->unk_3C = 0;
    entry->unk_40 = 0;
    FUN_001dace8(entry->heap, entry->unk_1C);
    entry->unk_1C = NULL;
    entry->unk_20 = 0;
    entry->unk_24 = 0;
    entry->unk_28 = 0;
    entry->unk_2C = 0;
    entry->unk_44 = 0;
    entry->unk_48 = 0;
    entry->unk_4C = 0;
    entry->state = 0;

    if (entry->unk_74 != NULL && loaded) {
        entry->unk_74->vfunc_10(entry);
    }
    return true;
}
#endif
}
