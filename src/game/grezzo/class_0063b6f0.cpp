/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B6F0 (include/grezzo/class_0063b6f0.h): its slot 1, among the leaf functions armlink moved
 * to the end of .text. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063b6f0.h"

#ifdef NON_MATCHING
// 8 words off, registers only: the game holds arg1 in ip while it loads the stack arguments; armcc saves r4 and r5
// and holds it in r4 (returning FUN_005d7bc0's value made no difference).
void Unk63B6F0::vfunc_04(void* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    FUN_005d7bc0(arg0, arg1, arg2, arg3, arg4);
}
#endif
