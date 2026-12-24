/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63BC30 (include/grezzo/class_0063bc30.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bc30.h"

void Unk63BC30::vfunc_0C() {
    if (timer > 0) {
        timer--;
    }
    if (FUN_0061c08c() != state) {
        if ((state = FUN_0061c08c()) != 0) {
            timer = 2;
        }
    }
}

s32 Unk63BC30::vfunc_10() {
    return FUN_00124df0(&unk_D4);
}
