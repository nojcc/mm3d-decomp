/* armcc 5.04 b82 matched TU. */
/* DmChar06_Init (0x3C7128): makes the cutscene model and sets a week event flag. Written from the game's code. */
#include "z_dm_char06.h"

extern "C" {

void DmChar06_Init(Actor* thisx, PlayState* play) {
    DmChar06* self = (DmChar06*)thisx;
    gCommonData.save.weekEventReg[33] |= 0x80;
    Actor_SetScale(&self->actor, 1.0f);
    self->alpha = 255;
    self->model = func_003B9C2C(&self->actor, play, 0, 1);
    self->actionFunc = DmChar06_HandleCutscene;
}

// 0x3C7188, mm's DmChar06_Destroy by the destroy slot of the actor's profile (0x669CF0); mm's is empty, MM3D's frees
// the model.
void FUN_003c7188(Actor* thisx, PlayState* play) {
    DmChar06* self = (DmChar06*)thisx;

    func_0048E654(&self->model);
}
}
