/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63AAFC (include/grezzo/class_0063aafc.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The memory is tested before the placement new, so
 * armcc drops the new-expression's own null test, as the game does. No key function is defined here, so this file
 * does not emit the vtable. */
#include "grezzo/class_0063aafc.h"
#include <new>

void* Unk63AAFC::FUN_005c4f54(void* mem, u32 size, void* arg) {
    if (mem == NULL || FUN_0060ad30(arg) > size) {
        return NULL;
    }
    new (mem) Unk63AB30();
    return mem;
}

void Unk63AAFC::FUN_005c4f94(Unk63AB30* obj) {
    if (obj != NULL) {
        obj->~Unk63AB30();
    }
}
