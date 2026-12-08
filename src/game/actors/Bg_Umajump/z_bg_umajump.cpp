/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Umajump/z_bg_umajump.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player; BgUmajump_StopCutscene's neigh comes on frame 9 in
 * MM3D (6 in mm).
 * func_80919F30 multiplies `(20.0f / scale.y) * Math_SinS(...)`, the divisor's quotient first (mm's
 * `Math_SinS(...) * (20.0f / scale.y)`). BgUmajump_PlayCutscene passes MM3D's extra arguments to
 * CutsceneManager_IsNext (0) and CutsceneManager_Queue (1).
 */
#include "game/actors/Bg_Umajump/z_bg_umajump.h"

extern "C" {

void BgUmajump_CheckDistance(BgUmajump* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if ((self->horse != NULL) && (player != NULL) &&
        (Math3D_Dist2D(self->horse->world.pos.x, self->horse->world.pos.z, player->world.pos.x, player->world.pos.z) <
         1400.0f)) {
        self->actionFunc = BgUmajump_PlayCutscene;
    }
}

void BgUmajump_StopCutscene(BgUmajump* self, PlayState* play) {
    if ((play->csCtx.curFrame > 8) && !self->hasSoundPlayed) {
        self->hasSoundPlayed = true;
        Audio_PlaySfx(NA_SE_EV_KID_HORSE_NEIGH);
    }

    if (play->csCtx.state == CS_STATE_IDLE) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->dyna.actor.update = Actor_Noop;
    }
}

void func_80919F30(BgUmajump* self, PlayState* play) {
    if (self->rotationTimer >= 90) {
        self->rotationTimer = 0;
    }

    self->rotationTimer++;
    self->dyna.actor.shape.yOffset =
        (20.0f / self->dyna.actor.scale.y) * Math_SinS((self->rotationTimer / 90.0f) * 0x10000);
}

void BgUmajump_PlayCutscene(BgUmajump* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_89_20);
        self->actionFunc = BgUmajump_StopCutscene;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
