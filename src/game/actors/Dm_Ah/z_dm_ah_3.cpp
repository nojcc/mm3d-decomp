/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Ah/z_dm_ah.c.
 * The action call, the skeleton update and func_80C1D458's blink, in one function. Its own file,
 * so the cutscene functions stay as they are.
 * MM3D's: the blink timer is FUN_001f7488(30, 30), and the eye index wraps at 3. */
#include "game/actors/Dm_Ah/z_dm_ah.h"

extern "C" {

void func_80C1D458(DmAh* self, PlayState* play) {
    self->unk_C94(self, play);
    SkelAnime_Update(&self->skelAnime);
    if (DECR(self->unk_CD4) == 0) {
        self->unk_CD6++;
        if (self->unk_CD6 >= 3) {
            self->unk_CD4 = FUN_001f7488(30, 30);
            self->unk_CD6 = 0;
        }
    }
}
}
