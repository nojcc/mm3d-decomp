/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A7A4 (include/grezzo/class_0063a7a4.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart.
 * FUN_0015ba74 (0x15BA74) clears the two functions. */
#include "grezzo/class_0063a7a4.h"

#ifdef NON_MATCHING
// 2 words off: the game moves size into r0 first and loads the function pointer into r1; armcc loads it into r2
// first. Holding the result in a local gave the same.
void* Unk63A7A4::vfunc_00(u32 size) {
    return D_006A40CC.unk_04(size);
}
#endif

void Unk63A7A4::vfunc_04(void* ptr) {
    if (ptr != NULL) {
        D_006A40CC.unk_08(ptr);
    }
}

void Unk63A7A4::vfunc_08() {
}

extern "C" {
void FUN_0015ba74(void) {
    D_006A40CC.unk_04 = NULL;
    D_006A40CC.unk_08 = NULL;
}
}
