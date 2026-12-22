/* armcc 5.04 b82 matched TU. */
/* FUN_00151ce4 (0x151CE4): frees its second argument into the list at +0x18 of the heap and counts the heap's
 * allocations down. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0012dd70(void* list, void* ptr); // 0x12DD70

void FUN_00151ce4(struct Unk63AF88* heap, void* ptr) {
    FUN_0012dd70(&heap->unk_04[5], ptr);
    heap->unk_54--;
}
}
