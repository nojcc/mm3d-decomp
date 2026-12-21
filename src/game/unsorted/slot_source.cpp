/* armcc 5.04 b82. */
/* Unk194BB4Src_GetUnk4C: one load and a return, so armlink's --inline replaced each call to it with the load and
 * --remove dropped it (symbols/removed.csv); FUN_00194bb4 keeps the call's mov r0, r2 and its frame. Written from the
 * game's code; no assert string names the file. */
#include "slot_source.h"

void* Unk194BB4Src_GetUnk4C(Unk194BB4Src* src) {
    return src->unk_4C;
}
