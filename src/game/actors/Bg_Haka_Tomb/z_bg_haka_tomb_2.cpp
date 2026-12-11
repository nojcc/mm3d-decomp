/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Tomb/z_bg_haka_tomb.c.
 * func_80BD66AC in its own unit so it does not reschedule func_80BD6768. The cutscene-id helper is
 * CutsceneManager_GetCurrentCsId, and the locked-on path stores func_80BD6768 instead of calling it. */
#include "game/actors/Bg_Haka_Tomb/z_bg_haka_tomb.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off, same size. play stays in r5; the game keeps it in r6. The three nops match.
void func_80BD66AC(BgHakaTomb* self, PlayState* play) {
    if (Flags_GetClear(play, self->dyna.actor.room)) {
        self->dyna.actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    }
    if ((CutsceneManager_GetCurrentCsId() < 0) && Flags_GetClear(play, self->dyna.actor.room)) {
        self->dyna.actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        if (self->dyna.actor.isLockedOn) {
            self->actionFunc = func_80BD6768;
        }
    } else {
        self->dyna.actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    }
}
#endif
}
