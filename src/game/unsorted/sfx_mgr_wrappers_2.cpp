/* FUN_002004d0 (0x2004D0): only calls Audio_PlaySfx (sfx_mgr_wrappers.cpp), the function after it; armlink's
 * --branchnop made the tail call a NOP (12 callers, among them 0x1F6D88, 0x3D9414 and 0x40E2D8). Its own unit, so
 * that armcc does not inline the callee. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" void FUN_002004d0(u32 sfxId) {
    Audio_PlaySfx(sfxId);
}
