/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/gamealloc.c.
 * GameAlloc_Malloc. `this` is `self`. The block is FUN_001df978 from DAT_0072f7f0, recording gamealloc.cpp:119. */
#include "gamealloc.h"
#include "source_locations.h"

extern "C" {

void* GameAlloc_Malloc(GameAlloc* self, size_t size) {
    GameAllocEntry* ptr =
        (GameAllocEntry*)FUN_001df978(DAT_0072f7f0, size + sizeof(GameAllocEntry), LOC_gamealloc_cpp_119);

    if (ptr != NULL) {
        ptr->size = size;
        ptr->prev = self->head;
        self->head->next = ptr;
        self->head = ptr;
        ptr->next = &self->base;
        self->base.prev = self->head;
        return ptr + 1;
    } else {
        return NULL;
    }
}
}
