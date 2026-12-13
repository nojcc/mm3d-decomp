/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * EnFall_FireRing_Update, in its own unit so EnFall_MoonsTear_Initialize stays inlined.
 * MM3D's edits: the ring alpha steps by (1 / 30.0f) * 2/3, and fireWallYScale steps by 0x147 * 2/3.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

#ifdef NON_MATCHING
// 20 off, same length. play is held in r6 where the game uses r5, and the scale.x load is hoisted
// above the alpha clamp's store.
void EnFall_FireRing_Update(Actor* thisx, PlayState* play) {
    EnFall* self = (EnFall*)thisx;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_450) &&
        play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_450)]->id == 5) {
        if (!(self->flags & FLAG_FIRE_RING_APPEARS)) {
            Actor_PlaySfx(&self->actor, NA_SE_IT_DM_RING_EXPLOSION);
        }
        self->flags |= FLAG_FIRE_RING_APPEARS;
    }
    if (self->flags & FLAG_FIRE_RING_APPEARS) {
        self->fireRingAlpha += (1 / 30.0f) * 2.0f / 3.0f;
        if (self->fireRingAlpha > 1.0f) {
            self->fireRingAlpha = 1.0f;
        }
        if (self->actor.scale.x < 18.0f) {
            self->actor.scale.x += 0.2f;
        }
        CopyF32(&self->actor.scale.z, &self->actor.scale.x);
        self->actor.scale.y = Math_SinS(self->fireWallYScale) * 5.0f;
        if (self->fireWallYScale < 0x4000) {
            self->fireWallYScale += 0x147 * 2 / 3;
        }
    }
}
#endif
}
