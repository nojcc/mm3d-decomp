/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B5FC (include/grezzo/class_0063b5fc.h): slots 1, 3 and 4. No assert string names the file, so
 * the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b5fc.h"

#ifdef NON_MATCHING
// 34 words off: the game keeps this in r5 and the index in r4 (as in slots 3 and 4), and holds the second loop's entry
// rather than this plus the index; armcc swaps the registers.
void Unk63B5FC::FUN_005d97cc() {
    u32 i;

    if (unk_050) {
        unk_052 = 1;
        for (i = 0; i < count; i++) {
            if (entries[i].unk_000 != NULL) {
                FUN_001cc864(unk_064, entries[i].unk_000);
                entries[i].unk_000 = NULL;
            }
        }
        for (i = 0; i < count; i++) {
            if (entries[i].unk_030 != NULL) {
                FUN_001d0cc0(entries[i].unk_030);
                entries[i].unk_030 = NULL;
            }
        }
        unk_064 = NULL;
        unk_0C = 0;
        unk_050 = 0;
        FUN_001cc85c(this);
    }
}
#endif

#ifdef NON_MATCHING
// 17 words off: the game loads unk_060 before calling the getter and keeps the index in r4 and this in r5; armcc loads
// unk_060 after the call and swaps the two registers.
void Unk63B5FC::FUN_005d93dc() {
    u32 i;

    Unk19405C::FUN_0019405c()->FUN_005d4a44(unk_060);
    for (i = 0; i < count; i++) {
        if (entries[i].unk_030 != NULL) {
            FUN_001d0d28(entries[i].unk_030);
        }
    }
    if (unk_0D) {
        FUN_001d0f1c(FUN_001b5c30(), &unk_044);
        unk_0D = 0;
    }
}

// 20 words off: the game builds the || without branches (flag != 0, then 1 if unk_055) and keeps the index in r4 and
// this in r5; armcc branches and swaps the registers.
void Unk63B5FC::FUN_005d9454(bool flag) {
    s8 on;
    u32 i;

    this->flag = flag;
    if (flag) {
        unk_055 = 1;
    }
    on = flag || unk_055;
    if (unk_054 != on) {
        for (i = 0; i < count; i++) {
            if (entries[i].unk_030 != NULL) {
                FUN_005d62c4(entries[i].unk_030, on);
            }
        }
        unk_054 = on;
    }
}
#endif
