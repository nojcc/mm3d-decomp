/* armcc 5.04 b82 matched TU. */
/* FUN_002327e4 (0x2327E4): draws an effect's model at a position, turned to the camera. FUN_0022d998 stores it in the
 * effect. Its animation stops while the game is paused or the actors are halted. The game copies the matrix it is
 * given (0x232808), then replaces it with the translation (0x232818). Written from the game's code. */
#include "unk_15817c.h"

extern "C" {

void FUN_002327e4(Unk15817CNode* self, PlayState* play, Actor* actor, MtxF* mtx, f32 effectScale, f32 frozenSteamScale,
                  f32 effectAlpha, Vec3f* pos) {
    Mtx34 modelMtx(*mtx);

    FUN_0021f63c(&modelMtx, MTXMODE_NEW, pos->x, pos->y, pos->z);
    Mtx_RotateYS(&modelMtx, Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000, MTXMODE_APPLY);
    FUN_0021d250(&modelMtx, MTXMODE_APPLY, effectScale, effectScale, effectScale);

    f32 speed = 1.0f;
    if ((play != NULL && (play->unk_0AAC & 1)) || play->haltAllActors) {
        speed = 0.0f;
    }
    self->model->materialAnim->SetSpeed(speed);
    FUN_001fe898(self->model, &modelMtx);
}
}
