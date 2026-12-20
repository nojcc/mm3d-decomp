/* armcc 5.04 b82 matched TU. */
/* The allocator class at vtable 0x63BB04 (Unk63BB04, include/z3Dactor.h): slot 6, which frees a block into the heap
 * it holds at +0x04. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. The destructor is not defined here (slots 0 and 1 are 0 in the game), so this file does not
 * emit the vtable. */
#include "global.h"

void Unk63BB04::Free(void* ptr) {
    if (ptr != NULL) {
        FUN_00151ce4(&this->heap, ptr);
    }
}
