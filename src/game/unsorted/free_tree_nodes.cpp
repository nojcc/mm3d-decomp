/* armcc 5.04 b82 matched TU. */
/* FUN_001bb0d0 (0x1BB0D0): frees a tree's node and the ones under it with its function at +0x20, the root apart.
 * Written from the game's code. */
#include "global.h"
#include "unk_1bb0d0.h"

extern "C" {

void FUN_001bb0d0(Unk1BB0D0* self, Unk1BB0D0Node* node) {
    if (node != &self->nil) {
        FUN_001bb0d0(self, node->left);
        FUN_001bb0d0(self, node->right);
        self->free(self, node);
    }
}
}
