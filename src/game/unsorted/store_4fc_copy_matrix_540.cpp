/* armcc 5.04 b82 matched TU. */
/* FUN_005e7d24 (0x5E7D24): stores its second argument at +0x4FC and copies the matrix its third points to into +0x540.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005e7d24(ModelMaterial* self, u32 value, MtxF* mtx) {
    self->unk_4FC = value;
    FUN_001fe8a0(&self->unk_540, mtx);
}
}
