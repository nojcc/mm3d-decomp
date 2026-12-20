/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x639DA0 (include/grezzo/class_00639da0.h): slot 0. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The visitor lives in an inline helper: its scope
 * ends before the appends, so the last append is a tail call, as in the game (a block in slot 0 itself does not end it
 * for armcc). */
#include "grezzo/class_00639da0.h"

static void Accept(Unk639DA0Obj* obj) {
    Unk61FD2C visitor(FUN_001dd0c4());

    obj->vfunc_08(&visitor);
}

void Unk639DA0::vfunc_00(Unk639DA0Obj* obj) {
    Accept(obj);
    FUN_00224104(lists->list0, obj);
    if (count - 1 > 0) {
        FUN_00224104(lists->list1, obj);
    }
}
