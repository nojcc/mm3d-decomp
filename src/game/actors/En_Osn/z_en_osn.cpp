/* armcc 5.04 b82. NON_MATCHING: see EnOsn_Update. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Osn/z_en_osn.c.
 * EnOsn_Update. `this` is `self`.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * MM3D's: the collider position is three CopyF32, the oc set is FUN_002130a4, and Actor_TrackPlayer takes
 * the focus position as Vec3fArg. */
#include "game/actors/En_Osn/z_en_osn.h"

extern "C" {

static void EnOsn_UpdateCollider(EnOsn* self, PlayState* play) {
    CopyF32(&self->collider.dim.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->collider.dim.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->collider.dim.pos.z, &self->actor.world.pos.z);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

#ifdef NON_MATCHING
// 33 off, two short. this stays in r4 where the game also keeps it in r5, and play is in r5 where the
// game uses r6. The collider position is three CopyF32 and the focus is Vec3fArg.
void EnOsn_Update(Actor* thisx, PlayState* play) {
    EnOsn* self = (EnOsn*)thisx;
    u32 isSwitchFlagSet = Flags_GetSwitch(play, 0);

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    SkelAnime_Update(&self->skelAnime);
    if (ENOSN_GET_TYPE(&self->actor) == OSN_TYPE_CHOOSE) {
        if (isSwitchFlagSet) {
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            EnOsn_UpdateCollider(self, play);
            self->actor.draw = EnOsn_Draw;
        } else {
            self->actor.draw = NULL;
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        }
    }
    Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
}
#endif
}
