/* RVCT 4.1 b1049 matched TU. */
/* FUN_001b4e50: undoes a link to an Unk17C7AC (include/unk_1b38e8.h): the player's pointer back to it is cleared when
 * it is this link, then the link's own, tested again as in UnkWeakRef's destructor. Its own file, as
 * Unk17C7AC::vfunc_1C calls it out of line. The names are placeholders. Written from the game's code. */
#include "unk_1b38e8.h"

extern "C" void FUN_001b4e50(Unk1B38E8Link* self) {
    if (self->object != NULL) {
        self->object->linkHolder.Release(self);
        if (self->object != NULL) {
            self->object = NULL;
        }
    }
}
