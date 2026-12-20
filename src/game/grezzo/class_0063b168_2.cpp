/* armcc 5.04 b82 matched TU. */
/* Unk63B168Lookup::Find, the second base of the class at vtable 0x63B168 (include/grezzo/class_0063b168.h), in a unit
 * of its own because armcc would inline it into Unk63B168::vfunc_14, where the game calls it. No zeldaret
 * counterpart. */
#include "grezzo/class_0063b168.h"

void* Unk63B168Lookup::Find(u32 index) {
    if (source == NULL) {
        return NULL;
    }
    return source->vfunc_08(index);
}
