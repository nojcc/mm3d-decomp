/* armcc 5.04 b82 matched TU. */
/* FUN_004093c0 (0x4093C0): makes the two models its type names, the second with a looping material animation. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk4093C0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ struct Unk68A768* info;
    /* 0x1FC */ Model* model1;
    /* 0x200 */ Model* model2;
} Unk4093C0;

extern "C" {

void FUN_004093c0(Actor* thisx, PlayState* play) {
    Unk4093C0* self = (Unk4093C0*)thisx;
    ZARInfo* zarInfo;

    Actor_ProcessInitChain(thisx, D_0068A764);
    self->model1 = NULL;
    self->model2 = NULL;
    self->info = &D_0068A768[thisx->params];
    if (self->info->model1 >= 0) {
        FUN_001f4fec(thisx, play, &self->model1, self->info->model1, NULL);
    }
    if (self->info->model2 >= 0) {
        zarInfo = FUN_001f4fec(thisx, play, &self->model2, self->info->model2, NULL);
    }
    if (self->info->anim >= 0) {
        CmabResource* anim = FUN_001f269c(zarInfo, self->info->anim);
        self->model2->materialAnim->SetAnim(anim);
        self->model2->materialAnim->SetLoop(true);
        self->model2->materialAnim->SetSpeed(1.0f);
    }
}
}
