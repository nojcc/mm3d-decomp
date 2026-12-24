/* armcc 5.04 b82 matched TU. */
/* FUN_006186bc (0x6186BC) and FUN_006186f8 (0x6186F8): call slot 12 of an Unk63C030
 * (include/grezzo/class_0063c030.h) when FUN_00610a88 is true for it, and when it is false. Written from the game's
 * code. */
#include "grezzo/class_0063c030.h"

extern "C" {

void FUN_006186bc(void* arg0, Unk63C030* obj) {
    if (FUN_00610a88(obj)) {
        obj->vfunc_30();
    }
}

void FUN_006186f8(void* arg0, Unk63C030* obj) {
    if (!FUN_00610a88(obj)) {
        obj->vfunc_30();
    }
}
}
