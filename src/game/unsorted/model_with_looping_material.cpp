/* armcc 5.04 b82 matched TU. */
/* FUN_003c8188 (0x3C8188): makes the actor's model with its material animation. Written from the game's code. */
#include "global.h"

struct Unk3C8188 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ struct Model* model;
}; // size = 0x258

extern "C" {

void FUN_003c8188(Actor* thisx, PlayState* play) {
    Unk3C8188* self = (Unk3C8188*)thisx;
    Actor_SetScale(&self->actor, 10.0f);
    self->model = (struct Model*)func_003B9C2C(&self->actor, play, 0, 1);
    CmabResource* anim = (CmabResource*)FUN_001f269c((ZARInfo*)FUN_0048e800(&self->actor, play), 0);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetLoop(1);
}
}
