/* armcc 5.04 b82 matched TU. */
/* FUN_005d7a74 (0x5D7A74): stops the ones that are playing, over the time it is given if there is one. FUN_001d0f28
 * (0x1D0F28): stops the ones that are playing, and lets go of all of them. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063b520.h"

extern "C" {

void FUN_005d7a74(Unk63B520* self, s32 frames) {
    Unk63B520Node* node;

    self->FUN_001d6aec();
    for (node = self->nodes; node != NULL; node = node->next) {
        if (node->unk_135) {
            if (frames >= 0) {
                FUN_005d43b4((Unk5D43B4*)node->unk_094, (u8)frames);
            }
            node->FUN_001d6f38();
        }
    }
}

void FUN_001d0f28(Unk63B520* self) {
    Unk63B520Node* node;

    self->FUN_001d6aec();
    for (node = self->nodes; node != NULL; node = node->next) {
        if (node->unk_135) {
            node->FUN_001d6f38();
        }
    }
    for (node = self->nodes; node != NULL; node = node->next) {
        FUN_001d6f20(node);
    }
    self->nodes = NULL;
    self->unk_005 = 0;
}
}
