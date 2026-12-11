/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c: func_80B7F290 (under NON_MATCHING), which calls
 * func_80B7F0A4 out of line (z_bg_ikana_block.cpp would inline it). Bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d; func_80B7EDC4 and func_80B7F360 are static (MM3D inlines them), and func_80B7EDC4 copies
 * world.pos.x and z with CopyF32; func_80B7F360 sets unk_22D last (mm: before velocity.y and actionFunc). CopyF32
 * copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: in func_80B7EDC4's return the game loads unk_220 before world.pos.y; armcc loads world.pos.y first
// (the same with the operands swapped).
static s32 func_80B7EDC4(BgIkanaBlock* self, PlayState* play) {
    s32 pad;
    Vec3f sp30;
    s32 bgId;

    CopyF32(&sp30.x, &self->dyna.actor.world.pos.x);
    sp30.y = self->dyna.actor.world.pos.y + self->unk_220 + 40.0f;
    CopyF32(&sp30.z, &self->dyna.actor.world.pos.z);

    self->dyna.actor.floorHeight = BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &self->dyna.actor.floorPoly,
                                                                 &bgId, &self->dyna.actor, &sp30);
    self->dyna.actor.floorBgId = bgId;

    return ((self->dyna.actor.world.pos.y + self->unk_220) - self->dyna.actor.floorHeight) < 2.0f;
}

static void func_80B7F360(BgIkanaBlock* self) {
    self->unk_22C &= ~7;
    self->unk_22C |= 4;
    self->dyna.actor.velocity.y = 0.0f;
    self->actionFunc = func_80B7F398;
    self->unk_22D = 1;
}

void func_80B7F290(BgIkanaBlock* self, PlayState* play) {
    s32 pad;

    Math_StepToF(&self->unk_21C, 2.0f, 0.4f);

    if (Math_StepToF(self->unk_214, self->unk_218, self->unk_21C)) {
        Player* player = GET_PLAYER(play);

        if (!func_80B7EB94(self, play)) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BLOCK_BOUND);
        }

        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;

        if (func_80B7EDC4(self, play)) {
            func_80B7F0A4(self);
        } else {
            func_80B7F360(self);
        }
    } else {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_ROCK_SLIDE);
    }
}
#endif
}
