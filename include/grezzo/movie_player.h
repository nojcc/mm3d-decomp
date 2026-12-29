// The movie player, 0xC88 bytes: FUN_00158ae0 (0x158AE0, src/game/grezzo/movie_player.cpp) makes it on first use and
// returns it. The location string of its allocation names MoviePlayer.cpp.
#ifndef MM3D_GREZZO_MOVIE_PLAYER_H
#define MM3D_GREZZO_MOVIE_PLAYER_H

#include "global.h"
#include "grezzo/locked_heap.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"

struct MoviePlayer {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ u8 unk_008; // FUN_00146360 reads it under the lock
    /* 0x009 */ u8 unk_009; // set once FUN_00144454 has set the player up
    /* 0x00A */ u8 unk_00A;
    /* 0x00B */ u8 unk_00B;
    /* 0x00C */ char unk_00C[0x168];
    /* 0x174 */ u32 thread[2]; // FUN_00162168 starts it
    /* 0x17C */ OsCriticalSection lock;
    /* 0x188 */ u8* stack; // 0x1000 bytes
    /* 0x18C */ LockedHeap heap;
    /* 0x1F0 */ void* heapStart;
    /* 0x1F4 */ u32 heapSize;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ Unk63BADC textures[2][2];
    /* 0x364 */ Unk1F202C samplers[2][2];
    /* 0x414 */ char unk_414[0x874];
}; // size = 0xC88

extern "C" {
// What FUN_00162168 reads of a thread's parameter: its size, and how it is copied, destroyed and run.
typedef struct Unk162168Type {
    /* 0x0 */ u32 size;
    /* 0x4 */ void (*copy)(uint32_t* src, uint32_t* dst);
    /* 0x8 */ void (*destroy)(void);
    /* 0xC */ void (*run)(void (*fn)(void*), void* obj);
} Unk162168Type;

void FUN_0015cbf8(uint32_t* src, uint32_t* dst);             // 0x15CBF8
void FUN_0015cc24(void);                                     // 0x15CC24: empty
void FUN_0015cc14(void (*fn)(void*), void* obj);             // 0x15CC14
void* FUN_00158b28(u32 size);                                // 0x158B28: allocates from the player's heap
void FUN_0015942c(void* ptr);                                // 0x15942C: frees into it
void* FUN_0015965c(u32 size);                                // 0x15965C
void FUN_0015b908(void* (*alloc)(u32), void (*free)(void*)); // 0x15B908
void FUN_0015ba3c(void* (*alloc)(u32), void (*free)(void*)); // 0x15BA3C
void FUN_0015ba8c(void* (*alloc)(u32), void (*free)(void*)); // 0x15BA8C
void FUN_00158d70(void);                                     // 0x158D70: the player's thread
s32 FUN_00162168(u32* thread, const Unk162168Type* type, void (*func)(void), void* param, void* stackBottom,
                 s32 priority, s32 coreNo, s32 arg7);  // 0x162168: starts a thread
u8 FUN_00146360(MoviePlayer* self);                    // 0x146360: returns unk_008
void FUN_00159310(MoviePlayer* self, const u16* path); // 0x159310: given a movie file's path
}

#endif
