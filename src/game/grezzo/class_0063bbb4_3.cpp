/* armcc 5.04 b82 matched TU. */
/* FUN_00610810 (0x610810): a resource's object at +0x574. FUN_005ec030 (0x5EC030): sets the two bytes at +6 and +7 of
 * a Unk5E373CState (the class a model keeps for each shape; include/grezzo/class_0063bbb4.h). Its one caller, at
 * 0x5ED630, passes the one at +0x90 of the object the constructor at 0x1329A8 builds. They are in a file of their own:
 * class_0063bbb4.cpp calls the first, and armcc would inline it there. No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). Written from the game's code. */
#include "grezzo/class_0063bbb4.h"

extern "C" {

Unk610810* FUN_00610810(Unk63BBB4Resource* res) {
    return &res->unk_574;
}

void FUN_005ec030(Unk5E373CState* self, u8 arg1, u8 arg2) {
    self->unk_6 = arg1;
    self->unk_7 = arg2;
}
}
