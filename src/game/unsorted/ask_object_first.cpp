/* armcc 5.04 b82 matched TU. */
/* FUN_0060b690 (0x60B690): asks the object at +8 first, while it is on, and then FUN_0060ce0c. Written from the
 * game's code. */
#include "global.h"
#include "sdk/sound_archive.h"
#include "unk_60b690.h"

extern "C" {

const char* FUN_0060b690(Unk60B690* self, u32 id) {
    const char* ret = self->Ask(id);

    if (ret == NULL) {
        ret = FUN_0060ce0c(self->unk_04, id);
    }
    return ret;
}
}
