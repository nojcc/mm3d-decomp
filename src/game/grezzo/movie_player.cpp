/* armcc 5.04 b82 matched TU. */
/* The movie player's heap: each function makes the player on first use, then takes or gives back a block; FUN_00158ae0
 * (0x158AE0) returns the player. The location string of its allocation names MoviePlayer.cpp. Written from the game's
 * code. No zeldaret counterpart. */
#include "grezzo/locked_heap.h"
#include "grezzo/movie_player.h"
#include "source_locations.h"

extern "C" {
extern MoviePlayer* D_00656768;

MoviePlayer* FUN_00168e50(MoviePlayer* self); // 0x168E50: its constructor
}

static inline MoviePlayer* GetMoviePlayer(void) {
    if (D_00656768 == NULL) {
        MoviePlayer* player = (MoviePlayer*)FUN_001df978(D_0072F7F0, sizeof(MoviePlayer), LOC_MoviePlayer_cpp_58);

        D_00656768 = player;
        if (player != NULL) {
            FUN_00168e50(player);
        }
    }
    return D_00656768;
}

extern "C" {

MoviePlayer* FUN_00158ae0(void) {
    return GetMoviePlayer();
}

void* FUN_00158b28(u32 size) {
    return GetMoviePlayer()->heap.Alloc(size, 0x80);
}

void FUN_0015942c(void* ptr) {
    if (ptr != NULL) {
        GetMoviePlayer()->heap.Free(ptr);
    }
}

void* FUN_0015965c(u32 size) {
    return GetMoviePlayer()->heap.Alloc(size, 4);
}

void FUN_005fce1c(void* self, void* ptr) {
    if (ptr != NULL) {
        GetMoviePlayer()->heap.Free(ptr);
    }
}

void* FUN_005fce94(void* self, u32 size) {
    return GetMoviePlayer()->heap.Alloc(size, 4);
}
}
