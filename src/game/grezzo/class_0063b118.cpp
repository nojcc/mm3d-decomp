/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B118 (include/grezzo/class_0063b118.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b118.h"

#ifdef NON_MATCHING
// 11 words off, registers only: the game moves this, arg0 and arg1 to ip, r2 and r3 before the listener check; armcc
// moves them after it.
s32 Unk63B118::vfunc_04(void* arg0, void* arg1) {
    s32 ret = 0;

    if (listener != NULL) {
        ret = listener->vfunc_0C(this, arg0, arg1);
    }
    return ret;
}

// 9 words off, registers only, as slot 1.
void Unk63B118::vfunc_00(void* arg0, void* arg1, void* arg2) {
    if (listener != NULL) {
        listener->vfunc_08(this, arg0, arg1, arg2);
    }
}
#endif
