/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Astr_Bombwall/z_bg_astr_bombwall.c.
 * FUN_005836d8, mm's BgAstrBombwall_Standing. `this` is `self`. SetupExploding is the action store: FUN_00443650 is
 * mm's BgAstrBombwall_Exploding. The actor's init, 0x4C7018, sets FUN_005836d8 (0x4C7300); its profile (0x65C410) has
 * object 0x267, OBJECT_ASTR_OBJ. */
#include "game/actors/Bg_Astr_Bombwall/z_bg_astr_bombwall.h"

extern "C" {

void FUN_005836d8(BgAstrBombwall* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        Flags_SetSwitch(play, BGASTRBOMBWALL_GET_SWITCH_FLAG(&self->dyna.actor));
        self->actionFunc = FUN_00443650;
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
}
