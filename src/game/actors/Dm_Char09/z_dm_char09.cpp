/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char09/z_dm_char09.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the skeleton updates
 * through FUN_005a916c, and func_80AB24BC (static: MM3D inlines it) steps its angles by mm's 0xBB8 and 0x1388 times 2/3
 * (30 frames a second). */
#include "game/actors/Dm_Char09/z_dm_char09.h"

extern "C" {

static void func_80AB24BC(DmChar09* self, PlayState* play) {
    self->unk_228 += 0xBB8 * 2 / 3;
    self->unk_22A += 0x1388 * 2 / 3;
    self->unk_204 = Math_SinS(self->unk_228) * 150.0f;
    self->unk_208 = Math_SinS(self->unk_22A) * 150.0f;
    self->unk_20C = Math_SinS(self->unk_228) * 150.0f;
}

void DmChar09_Update(Actor* thisx, PlayState* play) {
    DmChar09* self = (DmChar09*)thisx;

    FUN_005a916c(&self->skelAnime);
    self->actionFunc(self, play);
    DmChar09_HandleCutscene(self, play);
    func_80AB24BC(self, play);
    if ((play->csCtx.state != CS_STATE_IDLE) && self->unk_22E && DMCHAR09_GET_100(thisx)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_POSTMAN_WALK);
    }
}
}
