/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c.
 * func_80B7F398, in its own unit: z_bg_ikana_block.cpp defines func_80B7F0A4, which this calls, and
 * z_bg_ikana_block_2.cpp already has a static func_80B7EDC4. The fall is 2.0f * 2 / 3 and the step is times 2/3.
 * The damping is 1 - 0.05/3, mm's 0.95f scaled for 30 fps. func_80B7EDC4 and func_80B7EE70 are static because the
 * game inlines them.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

#ifdef NON_MATCHING
// 30 words off, one short. The game copies this into r6 (mov r6, r4) and addresses the block through r6; armcc keeps
// r4. The floor test also loads unk_220 and world.pos.y in the other order, as in func_80B7F290.
u16 SurfaceType_GetSfxOffset(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x2095E8

static s32 func_80B7EDC4(BgIkanaBlock* self, PlayState* play) {
    Vec3f pos;
    s32 bgId;

    CopyF32(&pos.x, &self->dyna.actor.world.pos.x);
    pos.y = self->dyna.actor.world.pos.y + self->unk_220 + 40.0f;
    CopyF32(&pos.z, &self->dyna.actor.world.pos.z);

    self->dyna.actor.floorHeight =
        BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &self->dyna.actor.floorPoly, &bgId, &self->dyna.actor, &pos);
    self->dyna.actor.floorBgId = bgId;

    return ((self->dyna.actor.world.pos.y + self->unk_220) - self->dyna.actor.floorHeight) < 2.0f;
}

static s32 func_80B7EE70(BgIkanaBlock* self, PlayState* play) {
    if (func_80B7EDC4(self, play)) {
        self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight - self->unk_220;
        return true;
    }
    return false;
}

void func_80B7F398(BgIkanaBlock* self, PlayState* play) {
    if (self->unk_22D > 0) {
        self->unk_22D--;
        return;
    }

    self->dyna.actor.velocity.y -= 2.0f * 2 / 3;
    self->dyna.actor.velocity.y *= 1.0f - 0.05f / 3.0f;

    if (self->dyna.actor.velocity.y < -30.0f) {
        self->dyna.actor.velocity.y = -30.0f;
    }

    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y * (2.0f / 3.0f);

    if (func_80B7EE70(self, play)) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BLOCK_BOUND);
        Actor_PlaySfx(&self->dyna.actor,
                      NA_SE_PL_WALK_GROUND + SurfaceType_GetSfxOffset(&play->colCtx, self->dyna.actor.floorPoly,
                                                                      self->dyna.actor.floorBgId));
        func_80B7F0A4(self);
    }
}
#endif
}
