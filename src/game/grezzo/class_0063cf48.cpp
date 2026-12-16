/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CF48. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv).
 *
 * vfunc_1C (0x603BC8) is left out: after the base's slot 7 it plays "loading" from the player "main" (mode 1),
 * but the game loads both names from a shared string block in .data (0x6B0B39), which C would not give. */
#include "grezzo/class_0063cf48.h"

Unk63CF48::~Unk63CF48() {
}
