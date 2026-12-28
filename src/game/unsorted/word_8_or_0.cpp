/* armcc 5.04 b82 matched TU. */
/* FUN_00181f5c (0x181F5C): a ring's capacity, 0 with no ring. FUN_00181f68 wraps at it. Written from the game's
 * code. */
#include "global.h"
#include "unk_16b5ac.h"

extern "C" {

u32 FUN_00181f5c(Unk16B5AC* self) {
    if (self == NULL) {
        return 0;
    }
    return self->capacity;
}
}
