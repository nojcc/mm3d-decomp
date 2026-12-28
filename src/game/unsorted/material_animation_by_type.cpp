/* armcc 5.04 b82 matched TU. */
/* FUN_003f2ca0 (0x3F2CA0): makes its model with the material animation its type picks, and queues the cutscene 123.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/Eff_Change/z_eff_change.h"

extern "C" {

void FUN_003f2ca0(Actor* thisx, PlayState* play) {
    EffChange* self = (EffChange*)thisx;

    self->actionFunc = FUN_00518828;
    thisx->draw = FUN_00451534;
    Actor_SetScale(thisx, 0.01f);
    self->unk_293 = 0;
    ZARInfo* zarInfo = FUN_001f4fec(thisx, play, &self->model, 31, NULL);
    self->step = 0;
    thisx->shape.rot.y = 0;
    CmabResource* anim = FUN_001f269c(zarInfo, D_0066BBDC[thisx->params & 7]);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetSpeed(1.0f);
    self->model->materialAnim->SetLoop(false);
    CutsceneManager_Queue(123, 1);
}
}
