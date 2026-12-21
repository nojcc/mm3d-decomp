/* armcc 5.04 b82 matched TU. */
/* FUN_00161234 (0x161234): the one Unk63A230 (include/grezzo/class_0063a230.h), a function-local static built on
 * first use. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"
#include "grezzo/class_0063a230.h"

extern "C" {

void* FUN_00161234(void) {
    static Unk63A230 sInstance;

    return &sInstance;
}
}
