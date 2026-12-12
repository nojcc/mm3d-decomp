/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.c.
 * ObjWturn_AwaitInversion in its own unit: defining it in z_obj_wturn.cpp reschedules ObjWturn_Idle.
 * SetupInversionCs is inlined. IsNext and Queue take the second argument the other cutscene calls take.
 * The setup also plays 0x1000444. Sine and cosine are Math_SinS and Math_CosS.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Wturn/z_obj_wturn.h"

extern "C" {

#ifdef NON_MATCHING
// 16 words off, same size. The calls, the player pool load and the three CopyF32 sites match. The two camera
// vectors sit 8 bytes lower than the game's and the frame is 36 bytes where the game's is 28. Declaring them in
// the other order does not move them.
void ObjWturn_AwaitInversion(ObjWturn* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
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
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
