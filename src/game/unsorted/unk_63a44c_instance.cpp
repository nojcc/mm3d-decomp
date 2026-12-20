/* armcc 5.04 b82 matched TU. */
/* FUN_00175a88 (0x175A88): the one Unk63A44C (include/grezzo/class_0063a44c.h), a function-local static built on
 * first use. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"
#include "grezzo/class_0063a44c.h"

extern "C" {

void* FUN_00175a88(void) {
    static Unk63A44C sInstance;

    return &sInstance;
}
}
