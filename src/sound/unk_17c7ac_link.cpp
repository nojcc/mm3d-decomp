/* RVCT 4.1 b1049 matched TU. */
/* FUN_001b4e50: undoes a link to an Unk17C7AC (include/sound/player.h): the player's pointer back to it is cleared when
 * it is this link, then the link's own, tested again as in UnkWeakRef's destructor. Its own file, as
 * Unk17C7AC::vfunc_1C calls it out of line. The names are placeholders. Written from the game's code. */
#include "sound/player.h"

struct Unk17C7ACLink {
    /* 0x0 */ Unk17C7AC* player;
};

extern "C" void FUN_001b4e50(void* link) {
    Unk17C7ACLink* self = (Unk17C7ACLink*)link;

    if (self->player != NULL) {
        self->player->linkHolder.Release(self);
        if (self->player != NULL) {
            self->player = NULL;
        }
    }
}
