/* armcc 5.04 b82 matched TU. */
/* FUN_00193dec (0x193DEC): takes an object out of the list its unk_018 holds it in and clears unk_018. FUN_005d41ec
 * (0x5D41EC) calls it. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063b378.h"

extern "C" {

void FUN_00193dec(LinkList* list, Unk63B378Base* obj) {
    list->Remove(&obj->unk_10C);
    FUN_00193e10(obj, list);
}
}
