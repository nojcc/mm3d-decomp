/* armcc 5.04 b82 matched TU. */
/* FUN_00222240 (0x222240), MM3D's: the archive of the object loaded in a slot (Object_GetLoadedEntry,
 * include/z3Dplay.h), by slot where FUN_001e8010 (z_skelanime_5.cpp) goes by object id. A slot out of range or not
 * loaded gives the archive of a NULL entry, as Actor_GetObjectZARInfo does. Eleven places call it. Written from the
 * game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

ZARInfo* FUN_00222240(s32 slot, PlayState* play) {
    return &Object_GetLoadedEntry(play, slot)->zarInfo;
}
}
