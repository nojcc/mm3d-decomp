/* armcc 5.04 b82 matched TU. */
/* FUN_0011f3a0 (0x11F3A0): frees the block of a heap whose memory starts at ptr, and joins it with its free neighbours
 * (FUN_00139824, in its own unit, since armcc would inline it here). Written from the game's code. */
#include "global.h"
#include "unk_139824.h"

extern "C" {

void FUN_0011f3a0(Unk139824* heap, void* ptr) {
    if (ptr != NULL) {
        Unk139824Block* block = &heap->head;

        while (true) {
            if (block->start == ptr) {
                break;
            }
            block = block->next;
            if (block == &heap->head) {
                block = NULL;
                break;
            }
        }

        block->size = -block->size;
        heap->unk_24 -= block->size;
        FUN_00139824(heap, block);
    }
}
}
