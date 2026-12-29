/* armcc 5.04 b82 matched TU. */
/* FUN_0034fc68 (0x34FC68): makes its model and starts its animation. Written from the game's code. */
#include "game/actors/Eff_Stk/z_eff_stk.h"

struct Unk34FC68;

typedef void (*Unk34FC68Func)(Unk34FC68* self, PlayState* play);

struct Unk34FC68Model {
    /* 0x00 */ char unk_00[0x98];
    /* 0x98 */ AnimPlayer* animPlayer;
};

struct Unk34FC68 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ Unk34FC68Func actionFunc;
    /* 0x204 */ Unk34FC68Model* model;
};

extern "C" {

void FUN_0034fc68(Unk34FC68* self, PlayState* play) {
    CmabResource* cmab;

    Actor_SetScale(&self->actor, 0.2f);
    self->actionFunc = (Unk34FC68Func)func_80BF0DE0;
    FUN_001f4fec(&self->actor, play, &self->model, 0, 0);
    cmab = FUN_001f269c(&Object_GetLoadedEntry(play, self->actor.objectSlot)->zarInfo, 0);
    self->model->animPlayer->SetAnim(cmab);
    self->model->animPlayer->SetSpeed(1.0f);
    self->model->animPlayer->SetLoop(true);
}
}
