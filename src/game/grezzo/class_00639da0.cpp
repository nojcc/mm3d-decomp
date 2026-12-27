/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x639DA0 (include/grezzo/class_00639da0.h): slot 0. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The visitor lives in an inline
 * function (Accept), so its scope ends before the appends. */
#include "grezzo/class_00639da0.h"

void Unk639DA0::vfunc_00(Unk639DA0Obj* obj) {
    Accept(obj);
    FUN_00224104(&lists[0], obj);
    if (count - 1 > 0) {
        FUN_00224104(&lists[2], obj);
    }
}
