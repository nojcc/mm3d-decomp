/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_001ef548 (0x1EF548) is mm's Player_UpperAction_CarryActor, with `this` as `self`. MM3D's: animations are
 * indices and FUN_00228f54 stands for PlayerAnimation_PlayLoop; with the Giant's Mask on, the carrying animation also
 * starts when another one plays (0x1EF5FC to 0x1EF60C); a Powder Keg has an animation of its own (0x1EF5BC to
 * 0x1EF5E8); and FUN_00224718 is mm's Player_UpperAction_0. */
#include "global.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

s32 FUN_001ef548(Player* self, PlayState* play) {
    Actor* heldActor = self->heldActor;

    if (heldActor == NULL) {
        FUN_001f1664(play, self);
    }

    if (FUN_00236bb0(play, self)) {
        return true;
    }

    if (self->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR) {
        if (self->currentMask != PLAYER_MASK_GIANT) {
            if (PlayerAnimation_Update(play, &self->skelAnimeUpper)) {
                if ((heldActor != NULL) && (heldActor->id == ACTOR_EN_BOM) && ((EnBom*)heldActor)->isPowderKeg) {
                    FUN_00228f54(&self->skelAnimeUpper, play, 828);
                } else {
                    FUN_00228f54(&self->skelAnimeUpper, play, 226);
                }
            }
        } else if (PlayerAnimation_Update(play, &self->skelAnimeUpper) ||
                   (self->skelAnimeUpper.unk_3C.animation != 226)) {
            FUN_00228f54(&self->skelAnimeUpper, play, 226);
        }

        if ((heldActor->id == ACTOR_EN_NIW) && (self->actor.velocity.y <= 0.0f)) {
            self->actor.terminalVelocity = -2.0f;
            self->actor.gravity = -0.5f;
            self->fallStartHeight = self->actor.world.pos.y;
        }
        return true;
    }

    return FUN_00224718(self, play);
}
}
