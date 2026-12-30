/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_80991738 (0x4440E0) is mm's, with the animation by index. `this` is `self`. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void func_80991738(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_SIDESTEP, -4.0f);
    self->actionFunc = func_8099177C;
}
}
