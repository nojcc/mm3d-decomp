/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_In/z_en_in.c.
 * func_808F3618, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. A path plays animation 9 and goes to func_808F3690; otherwise the action is the empty function. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void FUN_00521a94(EnIn* self, PlayState* play) {
    if (ENIN_GET_PATH_INDEX(&self->actor) != ENIN_PATH_INDEX_NONE) {
        EnIn_ChangeAnim(&self->skelAnime, ENIN_ANIM_9);
    }
    if (ENIN_GET_PATH_INDEX(&self->actor) != ENIN_PATH_INDEX_NONE) {
        self->actionFunc = func_808F3690;
    } else {
        self->actionFunc = EnIn_DoNothing;
    }
}
}
