/* FUN_005d5ea8 (0x5D5EA8): slot 0 of the vtable at 0x63B4F8, the destructor of a class derived from the one at
 * 0x63B4E4. It only calls that class's destructor, FUN_005d5eac (global_byte_loads.cpp, written there on a char*),
 * the function after it; armlink's --branchnop made the tail call a NOP. Its own unit, so that armcc does not inline
 * the callee. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_005d5eac(char* self); // 0x5D5EAC

void FUN_005d5ea8(char* self) {
    FUN_005d5eac(self);
}
}
