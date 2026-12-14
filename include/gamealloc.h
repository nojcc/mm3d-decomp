// The game's block allocator. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/gamealloc.h.
#ifndef MM3D_GAMEALLOC_H
#define MM3D_GAMEALLOC_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GameAllocEntry {
    /* 0x0 */ struct GameAllocEntry* next;
    /* 0x4 */ struct GameAllocEntry* prev;
    /* 0x8 */ size_t size;
    /* 0xC */ u32 unk_0C;
} GameAllocEntry; // size = 0x10

typedef struct GameAlloc {
    /* 0x00 */ GameAllocEntry base;
    /* 0x10 */ GameAllocEntry* head;
} GameAlloc; // size = 0x14

void* GameAlloc_Malloc(GameAlloc* self, size_t size); // 0x138D7C
void GameAlloc_Cleanup(GameAlloc* self);              // 0x110E70

#ifdef __cplusplus
}
#endif

#endif
