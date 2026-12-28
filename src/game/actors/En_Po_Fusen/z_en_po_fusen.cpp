/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Fusen/z_en_po_fusen.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's difference: EnPoFusen_Pop spawns the pop with params 1000
 * (mm: CLEAR_TAG_PARAMS(CLEAR_TAG_POP)) while FUN_001bee4c (MM3D's: the s16 at 0x687C14 is not -1) is true.
 * FUN_00430588 is mm's EnPoFusen_Destroy by the destroy slot of the actor's profile (0x6813CC); MM3D's also frees
 * the skeleton (0x4305A8). */
#include "game/actors/En_Po_Fusen/z_en_po_fusen.h"

extern "C" {

void EnPoFusen_Pop(EnPoFusen* self, PlayState* play) {
    s32 params = CLEAR_TAG_PARAMS(CLEAR_TAG_POP);

    if (FUN_001bee4c()) {
        params = 1000;
    }
    Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->actor.world.pos.x, self->actor.world.pos.y + 20.0f,
                self->actor.world.pos.z, 255, 255, 200, params, 1);
    Actor_PlaySfx(&self->actor, NA_SE_IT_BOMB_EXPLOSION);
    Actor_Kill(&self->actor);
}

void FUN_00430588(Actor* thisx, PlayState* play) {
    EnPoFusen* self = (EnPoFusen*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
