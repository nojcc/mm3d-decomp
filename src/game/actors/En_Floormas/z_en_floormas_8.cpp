/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c. FUN_002c6870 (mm's func_808D0F14), in its own file so the copies
 * of this shape stay as they are. `this` is `self`. The skeleton update is FUN_004cfab0, and the call when it finishes
 * is FUN_0030c0f4 (mm's func_808D0B08). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

void FUN_0030c0f4(EnFloormas* self);

void FUN_002c6870(EnFloormas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        FUN_0030c0f4(self);
    }
}
}
