/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.c.
 * ObjWturn_InversionCs in its own unit so it does not reschedule ObjWturn_Idle. The falling setup is inlined and
 * does not play Player_PlaySfx. The earthquake id already has SFX_FLAG folded in. */
#include "game/actors/Obj_Wturn/z_obj_wturn.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off, same size. GET_PLAYER is the pool literal 0x20DC, and play is kept in r6.
void ObjWturn_InversionCs(ObjWturn* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->actor.shape.rot.z, -0x8000, 0x200)) {
        Player* player = GET_PLAYER(play);

        self->actor.world.pos.y += self->actor.playerHeightRel;
        player->actor.shape.shadowAlpha = 0;
        Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_84);
        self->fallingFrame = 0;
        Play_DisableMotionBlur();
        self->actionFunc = ObjWturn_FallingCs;
    }
    Actor_PlaySfx_FlaggedCentered2(&self->actor, NA_SE_EV_EARTHQUAKE);
    Play_SetCameraRoll(play, self->subCamId, self->actor.shape.rot.z);
}
#endif
}
