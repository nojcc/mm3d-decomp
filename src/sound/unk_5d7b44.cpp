/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d7b44 (0x5D7B44): counts the delay of each of a track's voices down, and starts the release of those that are
 * due. Written from the game's code. */
#include "sound/track.h"

extern "C" {

static inline void Release(Unk63B520Node* node, Unk63B520* track) {
    if (node->delay == 0 && node->unk_094.unk_00 != 4 && track->state.unk_66 == 0) {
        FUN_005daa34(node);
    }
}

void FUN_005d7b44(Unk63B520* self) {
    if (self->unk_005 != 0) {
        for (Unk63B520Node* node = self->nodes; node != NULL; node = node->next) {
            if (node->delay > 0) {
                node->delay--;
            }
            Release(node, self);
            if (node->unk_137 == 0) {
                FUN_005da600(node, 1);
            }
        }
    }
}
}
