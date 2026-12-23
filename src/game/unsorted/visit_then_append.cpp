/* armcc 5.04 b82 matched TU. */
/* FUN_00592fbc (0x592FBC): has the object visit FUN_001dd0c4's object, appends it to the list and calls
 * FUN_001dd0c4. FUN_0011f000 (0x11F000): has the object visit FUN_001dd0c4's object and appends it to the list.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639da0.h"

struct Unk592FBC {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk639DA0Lists* lists;
};

static void Accept(Unk639DA0Obj* obj) {
    Unk61FD2C visitor(FUN_001dd0c4());

    obj->vfunc_08(&visitor);
}

struct Unk11F000 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ void* list;
};

extern "C" {

void FUN_00592fbc(Unk592FBC* self, Unk639DA0Obj* obj) {
    Accept(obj);
    FUN_00224104(self->lists, obj);
    FUN_001dd0c4();
}

void FUN_0011f000(Unk11F000* self, Unk639DA0Obj* obj) {
    Accept(obj);
    FUN_00224104(self->list, obj);
}
}
