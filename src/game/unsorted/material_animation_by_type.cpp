/* armcc 5.04 b82 matched TU. */
/* FUN_003f2ca0 (0x3F2CA0): makes its model with the material animation its type picks, and queues the cutscene 123.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk3F2CA0ActionFunc)(struct Unk3F2CA0* self, PlayState* play);

typedef struct Unk3F2CA0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model;
    /* 0x1FC */ char unk_1FC[0x92];
    /* 0x28E */ s16 unk_28E;
    /* 0x290 */ char unk_290[0x3];
    /* 0x293 */ u8 unk_293;
    /* 0x294 */ char unk_294[0x4];
    /* 0x298 */ Unk3F2CA0ActionFunc actionFunc;
} Unk3F2CA0;

extern "C" {

void FUN_003f2ca0(Actor* thisx, PlayState* play) {
    Unk3F2CA0* self = (Unk3F2CA0*)thisx;

    self->actionFunc = FUN_00518828;
    thisx->draw = FUN_00451534;
    Actor_SetScale(thisx, 0.01f);
    self->unk_293 = 0;
    ZARInfo* zarInfo = FUN_001f4fec(thisx, play, &self->model, 31, NULL);
    self->unk_28E = 0;
    thisx->shape.rot.y = 0;
    CmabResource* anim = FUN_001f269c(zarInfo, D_0066BBDC[thisx->params & 7]);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetSpeed(1.0f);
    self->model->materialAnim->SetLoop(false);
    CutsceneManager_Queue(123, 1);
}
}
