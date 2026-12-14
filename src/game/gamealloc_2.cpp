/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/gamealloc.c.
 * GameAlloc_Cleanup, in its own unit so GameAlloc_Malloc stays as it is.
 * `this` is `self`. Each block is freed with FUN_001dace8 from DAT_0072f7f0, where mm calls free. */
#include "gamealloc.h"

extern "C" {

void FUN_001dace8(void* heap, void* ptr);

void GameAlloc_Cleanup(GameAlloc* self) {
    GameAllocEntry* next = self->base.next;

    while (next != &self->base) {
        GameAllocEntry* cur = next;

        next = next->next;
        FUN_001dace8(DAT_0072f7f0, cur);
    }

    self->head = &self->base;
    self->base.next = &self->base;
    self->base.prev = &self->base;
}
}
