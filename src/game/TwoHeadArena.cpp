/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/TwoHeadArena.c: THA_AllocTailAlign16 (0x14C324; BgCheck_Allocate calls it) and THA_Init (0x1393A4; the
 * game state's arena setup calls it after GameAlloc_Malloc, as mm's GameState_InitArena does), with TwoHeadArena from
 * include/tha.h and ALIGN_MASK written out. THA_Reset is inlined. MM3D's THA_Init has no bzero of the arena first;
 * the other bodies are unchanged.
 * FUN_0014e314 has the body of mm's THA_GetRemaining, with s32 for its ptrdiff_t. */
#include "tha.h"

extern "C" {

void* THA_AllocTailAlign16(TwoHeadArena* tha, size_t size) {
    uintptr_t mask = ~(0x10 - 1);

    tha->tail = (void*)((((uintptr_t)tha->tail & mask) - size) & mask);
    return tha->tail;
}

static void THA_Reset(TwoHeadArena* tha) {
    tha->head = tha->start;
    tha->tail = (void*)((uintptr_t)tha->start + tha->size);
}

void THA_Init(TwoHeadArena* tha, void* start, size_t size) {
    tha->start = start;
    tha->size = size;
    THA_Reset(tha);
}

s32 FUN_0014e314(TwoHeadArena* tha) {
    return (uintptr_t)tha->tail - (uintptr_t)tha->head;
}
}
