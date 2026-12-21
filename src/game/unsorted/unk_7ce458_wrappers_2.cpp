/* FUN_001e9978 (0x1E9978): only calls Audio_PlaySfx_2 (unk_7ce458_wrappers.cpp), the function after it; armlink's
 * --branchnop made the tail call a NOP (callers 0x33BDA4 and 0x37F2FC). Its own unit, so that armcc does not inline
 * the callee. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_001e9978(u32 sfxId) {
    Audio_PlaySfx_2(sfxId);
}
}
