/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fish2/z_en_fish2.c. FUN_002c2bf0 (mm's func_80B2938C), in its own file so
 * EnFish2_ChangeAnim stays out of line. `this` is `self`. The action it stores is FUN_005390c8 (mm's func_80B293C4). */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

#define FISH2_ANIM_5 5

void FUN_005390c8(EnFish2* self, PlayState* play);

void FUN_002c2bf0(EnFish2* self) {
    EnFish2_ChangeAnim(self, FISH2_ANIM_5);
    self->unk_348 = 0;
    self->actionFunc = FUN_005390c8;
}
}
