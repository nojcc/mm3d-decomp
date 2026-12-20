/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B07C (include/grezzo/class_0063b07c.h): slot 2 (NON_MATCHING). The destructor is not defined
 * here, so this file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b07c.h"

#ifdef NON_MATCHING
// 4 words off: the game builds the temporary's address in r3 after the strb, armcc in ip before it (also with a local
// s8 and its address).
u8 Unk63B07C::vfunc_08(void* arg1, void* arg2, s32 arg3, s32 arg4) {
    return vfunc_10(arg1, arg2, arg4, arg3);
}
#endif
