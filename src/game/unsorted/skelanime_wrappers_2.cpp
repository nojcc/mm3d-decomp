/* FUN_00240c08 (0x240C08): only calls FUN_00240c0c (skelanime_wrappers.cpp, the animation's last frame), the
 * function after it; armlink's --branchnop made the tail call a NOP. Its own unit, so that armcc does not inline the
 * callee. Written from the game's code. */
#include "global.h"

s16 FUN_00240c08(SkelAnime* skelAnime, struct AnimationHeader* animation) {
    return FUN_00240c0c(skelAnime, animation);
}
