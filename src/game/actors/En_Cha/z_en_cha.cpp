/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Cha/z_en_cha.c.
 * EnCha_Update. `this` is `self`. The oc set is FUN_002130a4. EnCha_Ring queues the
 * cutscene: IsNext takes 0 and Queue takes 1.
 * EnCha_Draw draws two models where mm draws two display lists. */
#include "game/actors/En_Cha/z_en_cha.h"

extern "C" {

void EnCha_Update(Actor* thisx, PlayState* play) {
    EnCha* self = (EnCha*)thisx;

    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    self->actionFunc(self, play);
    if ((self->actor.shape.rot.z > -0x1F40) && (self->actor.shape.rot.z < 0x1F40)) {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}

void EnCha_Ring(EnCha* self, PlayState* play) {
    EnCha_Idle(self, play);
    if (self->actor.csId == CS_ID_NONE) {
        self->actionFunc = EnCha_Idle;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = EnCha_Idle;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

// 0x393F38, mm's EnCha_Draw. MM3D draws the model at +0x254 on a copy of the actor's modelMtx (0x393F50-0x393F70),
// moves and turns that matrix (0x393F74-0x394030), and draws the model at +0x258 on it.
void EnCha_Draw(Actor* thisx, PlayState* play) {
    EnCha* self = (EnCha*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->models[0] != NULL) {
        FUN_001fe898(self->models[0], &mtx);
        FUN_0020a898(self->models[0], 0);
    }
    Mtx_Translate(&mtx, -1094.0f, 4950.0f, 9.0f);
    Mtx_RotateXS(&mtx, self->actor.home.rot.x, MTXMODE_APPLY);
    if (self->models[1] != NULL) {
        FUN_001fe898(self->models[1], &mtx);
        FUN_0020a898(self->models[1], 0);
    }
}
}
