/* armcc 5.04 b82 matched TU. */
/* FUN_004885a0 (0x4885A0): makes its model and loops the material animation. Written from the game's code. */
#include "global.h"

struct Unk4885A0 { /* 0x000 */
    Actor actor;
    struct Model* model;
};

extern "C" {

void FUN_004885a0(Actor* thisx, PlayState* play) {
    Unk4885A0* self = (Unk4885A0*)thisx;
    Actor_ProcessInitChain(thisx, D_0068B62C);
    Actor_SetScale(thisx, 1.0f);
    CmabResource* anim = FUN_001f269c(Actor_GetObjectZARInfo(thisx, play), 0);
    self->model = (struct Model*)func_003B9C2C(thisx, play, 0, 1);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetLoop(1);
}
}
