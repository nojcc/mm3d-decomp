/* armcc 5.04 b82 matched TU. */
/* Two getters of Unk63BBB4Resource (include/grezzo/class_0063bbb4.h). The game has no copy of either: each is one
 * instruction, so armlink's --inline put that instruction at every call (Unk63BBB4::vfunc_58's ldrsb and ldr) and
 * --remove then dropped them (symbols/removed.csv). They are in a file of their own so that armcc calls them. No
 * assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063bbb4.h"

s8 Unk63BBB4Resource::GetUnk05() {
    return unk_05;
}

void* Unk63BBB4Resource::GetUnk68() {
    return unk_68;
}
