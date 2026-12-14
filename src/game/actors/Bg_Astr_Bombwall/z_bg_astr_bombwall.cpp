/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Astr_Bombwall/z_bg_astr_bombwall.c.
 * BgAstrBombwall_Standing. `this` is `self`. SetupExploding is the action store.
 * FUN_005836d8 is the other copy of that shape; it stores FUN_00443650, not Exploding. */
#include "game/actors/Bg_Astr_Bombwall/z_bg_astr_bombwall.h"

extern "C" {

void FUN_00582154(BgAstrBombwall* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        Flags_SetSwitch(play, BGASTRBOMBWALL_GET_SWITCH_FLAG(&self->dyna.actor));
        self->actionFunc = BgAstrBombwall_Exploding;
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}

// The other copy of that shape. It stores FUN_00443650, not BgAstrBombwall_Exploding (0x44334C).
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
