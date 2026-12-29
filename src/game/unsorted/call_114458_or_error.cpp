/* armcc 5.04 b82 matched TU. */
/* FUN_0013cb38 (0x13CB38): makes a heap in the memory it is given: calls FUN_00114458 on the heap's +0x18,
 * FUN_001622ec when that fails, and clears the word at +0x54. Written from the game's code. */
#include "global.h"
#include "grezzo/locked_heap.h"

extern "C" {

s32 FUN_00114458(int32_t* p, void* start, u32 size, u16 arg3); // 0x114458

void FUN_0013cb38(Unk63AF88* heap, void* start, u32 size, u32 arg3) {
    if (FUN_00114458(&heap->unk_04[5], start, size, arg3) == 0) {
        FUN_001622ec();
    }
    heap->unk_54 = 0;
}
}
