/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Yb/z_en_yb.c: EnYb_WaitForMidnight, in its own unit.
 * Body as mm's but for `this`, which is `self`. MM3D inlines EnYb_UpdateAnimation as SkelAnime_Update.
 * The alpha step is 5 scaled to 30 fps. The cap is above 252, where mm caps above 250. The proximity music is
 * Actor_PlaySeq_FlaggedKamaroDance, where mm calls EnYb_EnableProximityMusic.
 */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

void EnYb_WaitForMidnight(EnYb* self, PlayState* play) {
    if (CURRENT_TIME < CLOCK_TIME(6, 0)) {
        SkelAnime_Update(&self->skelAnime);
        self->alpha += (s16)(s32)(5 * 2.0f / 3.0f + 0.5f);
        if (self->alpha > 252) {
            self->alpha = 255;
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actionFunc = EnYb_Idle;
        }
        Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
    }
}
}
