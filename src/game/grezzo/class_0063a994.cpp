/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A994 (include/grezzo/class_0063a994.h): slot 0. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a994.h"

bool Unk63A994::FUN_006152b4(Unk63A994Window* window, s32 flag) {
    void* current = D_00656010; // the game reads it whether or not flag is set

    if (flag && current == window) {
        window->vfunc_28(2);
        return true;
    }
    return false;
}
