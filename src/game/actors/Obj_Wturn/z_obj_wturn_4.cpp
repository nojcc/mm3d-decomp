/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.c.
 * ObjWturn_AwaitInversion in its own unit: defining it in z_obj_wturn.cpp reschedules ObjWturn_Idle.
 * ObjWturn_SetupInversionCs is static: MM3D inlines it. IsNext and Queue take the second argument the other cutscene
 * calls take (0x3E6B44, 0x3E6C34).
 * The setup also plays 0x1000444 (0x3E6C1C). Sine and cosine are Math_SinS and Math_CosS.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Wturn/z_obj_wturn.h"

extern "C" {

static void ObjWturn_SetupInversionCs(ObjWturn* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f subCamEye;
    Vec3f subCamAt;

    CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
    Play_EnableMotionBlur(140);
    self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_21);
    CopyF32(&subCamAt.x, &player->actor.focus.pos.x);
    CopyF32(&subCamAt.z, &player->actor.focus.pos.z);
    CopyF32(&subCamAt.y, &player->actor.focus.pos.y);
    subCamEye.x = (Math_SinS(self->actor.shape.rot.y) * 150.0f) + subCamAt.x;
    subCamEye.z = (Math_CosS(self->actor.shape.rot.y) * 150.0f) + subCamAt.z;
    subCamEye.y = subCamAt.y + 4.0f;
    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCamEye);
    self->actionFunc = ObjWturn_InversionCs;
    Actor_PlaySfx_FlaggedCentered2(&self->actor, 0x1000444);
}

void ObjWturn_AwaitInversion(ObjWturn* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        ObjWturn_SetupInversionCs(self, play);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
