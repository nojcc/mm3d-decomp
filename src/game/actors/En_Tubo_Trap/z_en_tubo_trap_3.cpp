/* armcc 5.04 b82. NON_MATCHING: see EnTuboTrap_Idle. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tubo_Trap/z_en_tubo_trap.c.
 * EnTuboTrap_Idle, in its own unit so it does not sit beside the other units' data.
 * `this` is `self`.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * MM3D's: the rise by form is sTransformationHeight, and the start sound is 0x100031A. */
#include "game/actors/En_Tubo_Trap/z_en_tubo_trap.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// 9 off, same length. The actor's y and the player's y are in swapped float registers in both compares.
// The height is read after the target height is stored (0x570384, 0x570388).
void EnTuboTrap_Idle(EnTuboTrap* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 currentHeight;
    f32 transformationHeight;
    s16 startingRotation;

    if ((self->actor.xzDistToPlayer < 200.0f) && (self->actor.world.pos.y <= player->actor.world.pos.y)) {
        startingRotation = self->actor.home.rot.z;
        if ((startingRotation == 0) || (self->actor.playerHeightRel <= (startingRotation * 10.0f))) {
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_ENEMY);
            self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_UPDATE_CULLING_DISABLED);
            transformationHeight = sTransformationHeight[player->transformation];
            self->targetHeight = player->actor.world.pos.y + transformationHeight;
            currentHeight = self->actor.world.pos.y;
            if (self->targetHeight < currentHeight) {
                self->targetHeight = currentHeight;
                self->targetHeight += transformationHeight;
            }
            CopyVec3f(&self->originPos, &self->actor.world.pos);
            Actor_PlaySfx(&self->actor, NA_SE_EV_POT_MOVE_START);
            self->actionFunc = EnTuboTrap_Levitate;
        }
    }
}
#endif
}
