/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.c.
 * EnMinifrog_NextFrogReturned, in its own unit so the matched functions in z_en_minifrog.cpp are left alone.
 * `this` is `self`. The talk animation is the index 0x142 (mm's gPlayerAnim_link_normal_talk_free_wait). */
#include "game/actors/En_Minifrog/z_en_minifrog.h"

extern "C" {

void EnMinifrog_NextFrogReturned(EnMinifrog* self, PlayState* play) {
    EnMinifrog_Jump(self);
    if (self->timer > 0) {
        self->timer--;
    } else {
        self->actionFunc = EnMinifrog_ContinueChoirCutscene;
        self->flags &= ~((0x2 << FROG_YELLOW) | (0x2 << FROG_CYAN) | (0x2 << FROG_PINK) | (0x2 << FROG_BLUE) |
                         (0x2 << FROG_WHITE));
        play->setPlayerTalkAnim(play, 0x142, ANIMMODE_LOOP);
    }
}
}
