/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63ABB0 (include/grezzo/class_0063abb0.h): its slots 0 and 1 (1 NON_MATCHING), among the leaf
 * functions armlink moved to the end of .text. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063abb0.h"

#ifdef NON_MATCHING
// The game loads groups and unk_28 together (ldm, with r4 pushed for the offset 2); armcc loads them one at a time.
void* Unk63ABB0::FUN_0060aebc(s32 group, s32 index) {
    return unk_28[groups[group].first + index];
}
#endif

void* Unk63ABB0::FUN_0060aee4(s32 index) {
    return unk_20[index].unk_00;
}
