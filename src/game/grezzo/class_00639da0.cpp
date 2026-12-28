/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x639DA0 (include/grezzo/class_00639da0.h): slot 0. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The visitor lives in an inline
 * function (Accept), so its scope ends before the appends.
 * FUN_0011118c (0x11118C) makes the four lists and empties them, as the constructor (0x11F04C) does.
 * Written from the game's code. */
#include "grezzo/class_00639da0.h"
#include "source_locations.h"
#include <new>

void Unk639DA0::vfunc_00(Unk639DA0Obj* obj) {
    Accept(obj);
    FUN_00224104(&lists[0], obj);
    if (count - 1 > 0) {
        FUN_00224104(&lists[2], obj);
    }
}

void Unk639DA0::FUN_0011118c() {
    s32 i;

    lists = new (std::nothrow) Unk63C0C8[3];
    for (i = 0; i < 3; i++) {
        FUN_001332b4(&lists[i]);
    }
    unk_08 = new (FUN_001df978(D_0072F7F0, sizeof(Unk63C0C8), LOC_SceneGraph_cpp_41)) Unk63C0C8;
    FUN_001332b4(unk_08);
    for (i = 0; i < 3; i++) {
        FUN_001332c0(&lists[i]);
    }
    FUN_001332c0(unk_08);
    count = 0;
}
