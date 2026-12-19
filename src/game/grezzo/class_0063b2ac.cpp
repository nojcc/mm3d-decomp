/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B2AC (include/grezzo/class_0063b2ac.h): its slot 3. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b2ac.h"

#ifdef NON_MATCHING
// The game adds 0x2800 and 0x2F4 to self and loads from there, as slot 4 does; here armcc folds the getter into one
// load at 0x2000 + 0xAF4. An inline IsLinked() gave the same.
bool Unk63B2AC::FUN_005d4888() {
    return linkHolder.Get() != NULL;
}
#endif

#ifdef NON_MATCHING
// 2 words off: for the last fade the game tests bit 1 of the twice-shifted mask (lsl #30, lsrs #31); armcc shifts a
// third time and tests bit 0.
void Unk63B2AC::FUN_005d4724() {
    u32 mask;
    s32 i;

    Unk63B378Base::FUN_005d40dc();
    mask = fadeMask;
    for (i = 0; i < 4; i++) {
        if (mask & 1) {
            fades[i].Step();
        }
        mask >>= 1;
    }
}
#endif
