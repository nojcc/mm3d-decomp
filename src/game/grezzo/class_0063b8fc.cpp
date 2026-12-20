/* armcc 5.04 b82 matched TU. */
/* The factory at vtable 0x63B8FC (include/grezzo/class_0063b8fc.h): slot 2. Slot 0 is not defined here, so this file
 * does not emit the vtable, and Unk63B830's destructor is not either, so neither is its vtable (symbols/data.csv names
 * it). The placement new is guarded with a null test of the memory, as the game does. No assert string names the file,
 * so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b8fc.h"
#include <new>

void* Unk63B8FC::vfunc_08(void* mem) {
    return new (mem) Unk63B830();
}
