/* FUN_00156b18 (0x156B18): only calls FUN_00156b1c (zero_stores_byte_tests.cpp), the function after it; armlink's
 * --branchnop made the tail call a NOP (callers 0x132110 and 0x5EB0D8). Its own unit, so that armcc does not inline
 * the callee. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_00156b18(struct Unk156B1C* self) {
    FUN_00156b1c(self);
}
}
