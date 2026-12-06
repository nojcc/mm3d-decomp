/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Umajump/z_bg_umajump.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player; BgUmajump_StopCutscene's neigh comes on frame 9 in
 * MM3D (6 in mm). */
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
}
