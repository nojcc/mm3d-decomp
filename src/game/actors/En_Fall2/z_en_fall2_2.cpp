/* armcc 5.04 b82 matched TU. */
/* FUN_0039814c (0x39814C): makes its model with its material animation and starts EnFall2_HandleCutscene. Written from
 * the game's code. */
#include "game/actors/En_Fall2/z_en_fall2.h"

extern "C" {

void FUN_0039814c(Actor* thisx, PlayState* play) {
    EnFall2* self = (EnFall2*)thisx;

    Actor_SetScale(&self->actor, 1.0f);
    self->actionFunc = (EnFall2ActionFunc)FUN_0058abc8;
    ZARInfo* zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 3, NULL);
    CmabResource* anim = FUN_001f269c(zarInfo, 0);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(1.0f);
    Actor_SetScale(&self->actor, 0.02f);
    self->alphaLevel = 0.0f;
    self->actionFunc = EnFall2_HandleCutscene;
    self->cueType = 0x231;
}
}
