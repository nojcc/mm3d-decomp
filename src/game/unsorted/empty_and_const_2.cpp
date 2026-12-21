/* FUN_0016ae7c (0x16AE7C): only calls FUN_0016ae80 (empty_and_const.cpp, an empty function), the function after it;
 * armlink's --branchnop made the tail call a NOP (caller 0x3022E8). Its own unit, so that armcc does not inline the
 * callee. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_0016ae80(void); // 0x16AE80

void FUN_0016ae7c(void) {
    FUN_0016ae80();
}
}
