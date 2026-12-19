/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63BA50 (include/grezzo/class_0063ba50.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063ba50.h"

s32 Unk63BA50::FUN_005e1574(s32 arg0, s32 arg1) {
    s32 ret = FUN_004cdf24(arg0, arg1, 1);

    return (ret == 0x10000) ? 0x1010000 : (ret | 0x2000000);
}

s32 Unk63BA50::FUN_005e15a0(s32 arg0, s32 arg1) {
    s32 ret = FUN_004cdf24(arg0, arg1, 0);

    return (ret == 0x10000) ? 0x1010000 : (ret | 0x2000000);
}

s32 Unk63BA50::FUN_005e15cc(s32 arg0, s32 arg1) {
    s32 ret = FUN_004cdf24(arg0, arg1, 0);

    return (ret == 0x10000) ? 0x1010000 : (ret | 0x2000000);
}
