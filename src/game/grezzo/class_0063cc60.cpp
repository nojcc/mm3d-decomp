/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CC60 (include/grezzo/class_0063cc60.h): slot 4. The destructor is not defined here, so this
 * file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063cc60.h"

s32 Unk63CC60::FUN_006020cc(s32 arg0, s32 arg1) {
    s32 ret = FUN_004cdf24(arg0, arg1, 0);

    return (ret == 0x10000) ? 0x1010000 : (ret | 0x2000000);
}
