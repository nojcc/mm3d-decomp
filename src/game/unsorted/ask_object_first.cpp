/* armcc 5.04 b82 matched TU. */
/* FUN_0060b690 (0x60B690): asks the object at +8 first, while it is on, and then FUN_0060ce0c. Written from the
 * game's code. */
#include "global.h"
#include "unk_60b690.h"

extern "C" {

void* FUN_0060b690(Unk60B690* self, s32 arg) {
    void* ret = self->Ask(arg);

    if (ret == NULL) {
        ret = FUN_0060ce0c(self->unk_04, arg);
    }
    return ret;
}
}
