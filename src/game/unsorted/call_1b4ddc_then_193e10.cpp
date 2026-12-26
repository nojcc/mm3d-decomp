/* armcc 5.04 b82 matched TU. */
/* FUN_00193dec (0x193DEC): takes an object out of the list its unk_18 holds it in and clears unk_18. FUN_005d41ec
 * (0x5D41EC) calls it. Written from the game's code. */
#include "global.h"
#include "sound/player.h"

extern "C" {

void FUN_00193dec(LinkList* list, Unk193F34* obj) {
    list->Remove(&obj->unk_10C);
    FUN_00193e10(obj, list);
}
}
