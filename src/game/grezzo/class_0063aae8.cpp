/* armcc 5.04 b82 matched TU. */
/* The UiWidget factory's slot 0 (include/grezzo/class_0063aae8.h), among the leaf functions armlink moved to the end
 * of .text. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret
 * counterpart. It is the class's key function, so this file emits the vtable (_ZTV9Unk63AAE8 in symbols/data.csv).
 * UiWidget is not a complete C++ class here, so the size is written out. Slot 1 calls slot 0 with no argument, so slot
 * 0 takes none. The memory is tested before the placement new, so armcc drops the new-expression's own null test, as
 * the game does. Slot 2 destroys a widget through its virtual destructor. */
#include "grezzo/class_0063aae8.h"
#include <new>

u32 Unk63AAE8::FUN_0060ad28() {
    return 0x13C;
}

void* Unk63AAE8::FUN_005c4f00(void* mem, u32 size, void* arg) {
    if (mem == NULL || FUN_0060ad28() > size) {
        return NULL;
    }
    new (mem) UiWidget();
    return mem;
}

void Unk63AAE8::FUN_005c4f3c(UiWidget* obj) {
    if (obj != NULL) {
        obj->~UiWidget();
    }
}
