/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B168 (include/grezzo/class_0063b168.h): slots 4 and 5. Slot 0 is not defined here, so this
 * file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b168.h"

void* Unk63B168::vfunc_10(u32 index) {
    if (table == NULL) {
        return NULL;
    }
    if (table->count <= index) {
        return NULL;
    }
    return table->entries[index];
}

void* Unk63B168::vfunc_14(u32 index) {
    void* entry;

    if (handler != NULL) {
        entry = handler->vfunc_08(index);
        if (entry != NULL) {
            return entry;
        }
    }
    entry = Find(index);
    if (entry != NULL) {
        return entry;
    }
    return vfunc_10(index);
}
