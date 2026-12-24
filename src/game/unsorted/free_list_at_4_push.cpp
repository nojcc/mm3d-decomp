/* armcc 5.04 b82 matched TU. */
/* FUN_00616a48 (0x616A48): slot 1 of the class whose vtable address point is 0x63B138: gives a block back to the
 * free list at +4. Written from the game's code. */
#include "grezzo/class_0063b6c0.h"

struct Unk616A48 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk63B6C0FreeList freeList;
};

extern "C" {

void FUN_00616a48(Unk616A48* self, void* block) {
    Unk63B6C0FreeList* freeList = &self->freeList;

    if (block != NULL) {
        freeList->Push(block);
    }
}
}
