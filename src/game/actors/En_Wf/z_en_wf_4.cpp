/* armcc 5.04 b82 matched TU. */
/* FUN_004440e0 (0x4440E0): starts the animation 2 and sets the function at +0xCFC to func_8099177C. Written from the
 * game's code. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void FUN_004440e0(EnWf* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_WF_ANIM_SIDESTEP, -4.0f);
    self->actionFunc = func_8099177C;
}
}
