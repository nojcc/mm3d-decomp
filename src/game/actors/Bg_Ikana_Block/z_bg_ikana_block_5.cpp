/* armcc 5.04 b82. NON_MATCHING: see func_80B7F034. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c.
 * func_80B7F034, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`. The floor test and the raycast are inlined, and so is the setup that follows a hit.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * MM3D's: enabling the collision is FUN_004e9810. */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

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

static s32 func_80B7EEB4(BgIkanaBlock* self, PlayState* play) {
    func_80B7EDC4(self, play);
    if (self->dyna.actor.floorHeight > (BGCHECK_Y_MIN + 1.0f)) {
        if (DynaPoly_GetActor(&play->colCtx, self->dyna.actor.floorBgId) != NULL) {
            self->dyna.actor.world.pos.y = self->dyna.actor.floorHeight - self->unk_220;
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// 17 off, one short. this stays in r4 where the game also keeps it in r6, and 40 is in s1 where the game
// preloads it in s0. The x and z of the raycast are CopyF32.
void func_80B7F034(BgIkanaBlock* self, PlayState* play) {
    if (self->unk_22D > 0) {
        self->unk_22D--;
    }
    if (func_80B7EEB4(self, play)) {
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        self->dyna.actor.draw = func_80B7F564;
        self->unk_22B = 0;
        self->unk_22C &= ~7;
        self->unk_22C |= 1;
        self->actionFunc = func_80B7F0D0;
    }
}
#endif
}
