// The movie player, 0xC88 bytes: FUN_00158ae0 (0x158AE0, src/game/grezzo/movie_player.cpp) makes it on first use and
// returns it. The location string of its allocation names MoviePlayer.cpp.
#ifndef MM3D_GREZZO_MOVIE_PLAYER_H
#define MM3D_GREZZO_MOVIE_PLAYER_H

#include "global.h"
#include "grezzo/locked_heap.h"

struct MoviePlayer {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ u8 unk_008; // FUN_00146360 reads it under the lock
    /* 0x009 */ char unk_009[0x173];
    /* 0x17C */ OsCriticalSection lock;
    /* 0x188 */ char unk_188[0x4];
    /* 0x18C */ LockedHeap heap;
    /* 0x1F0 */ char unk_1F0[0xA98];
}; // size = 0xC88

extern "C" {
u8 FUN_00146360(MoviePlayer* self);                    // 0x146360: returns unk_008
void FUN_00159310(MoviePlayer* self, const u16* path); // 0x159310: given a movie file's path
}

#endif
