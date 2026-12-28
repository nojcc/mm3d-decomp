/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Mirror/z_bg_ikana_mirror.c.
 * FUN_004d5fd8, mm's BgIkanaMirror_Update. `this` is `self`. */
#include "game/actors/Bg_Ikana_Mirror/z_bg_ikana_mirror.h"

extern "C" {

// 0x4D5FD8, mm's BgIkanaMirror_Update by the update slot of the actor's profile (0x65D3DC).
void FUN_004d5fd8(Actor* thisx, PlayState* play) {
    BgIkanaMirror* self = (BgIkanaMirror*)thisx;

    self->actionFunc(self, play);
}
}
