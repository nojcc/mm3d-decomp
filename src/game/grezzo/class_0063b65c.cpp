/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B65C (include/grezzo/class_0063b65c.h): its slot 4. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b65c.h"

#ifdef NON_MATCHING
// armcc skips the first pass's i > 15 test (it knows i is 0) with a branch into the loop; the game tests every pass.
// The getter defined after the caller gave the same.
void Unk63B65C::FUN_005d9e84(bool flag) {
    s32 i;

    this->flag = flag;
    for (i = 0; i < 16; i++) {
        Unk63B65CChild* child = GetChild(i);

        if (child != NULL) {
            FUN_005d7a0c(child, flag);
        }
    }
}
#endif
