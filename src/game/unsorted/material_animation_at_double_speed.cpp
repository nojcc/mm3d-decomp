/* armcc 5.04 b82 matched TU. */
/* FUN_003c3d8c (0x3C3D8C): sets itself up to grow, and makes its model with its material animation at twice the
 * speed. FUN_0041ad94 (0x41AD94): sets itself up to grow, and makes its model with its material animation at twice
 * the speed. Written from the game's code. */
#include "global.h"

typedef void (*Unk3C3D8CActionFunc)(struct Unk3C3D8C* self, PlayState* play);

typedef struct Unk3C3D8C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 unk_1F8;
    /* 0x1FA */ s16 unk_1FA;
    /* 0x1FC */ u8 unk_1FC;
    /* 0x1FD */ char unk_1FD[0xF];
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ Unk3C3D8CActionFunc actionFunc;
    /* 0x218 */ Model* model;
} Unk3C3D8C;

extern "C" {

void FUN_003c3d8c(Actor* thisx, PlayState* play) {
    Unk3C3D8C* self = (Unk3C3D8C*)thisx;

    Actor_ProcessInitChain(&self->actor, D_0065C308);
    self->unk_1F8 = 0;
    self->unk_20C = 1.0f;
    self->actionFunc = FUN_0058b768;
    Actor_SetScale(&self->actor, 0.01f);
    self->unk_1FC = 100;
    self->unk_1FA = 0;
    self->unk_210 = 0.0f;
    ZARInfo* zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 3, NULL);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 3));
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(2.0f);
}

void FUN_0041ad94(Actor* thisx, PlayState* play) {
    Unk3C3D8C* self = (Unk3C3D8C*)thisx;

    Actor_ProcessInitChain(&self->actor, D_0065C32C);
    self->unk_1F8 = 0;
    self->unk_20C = 1.0f;
    self->actionFunc = FUN_0058c1a4;
    Actor_SetScale(&self->actor, 0.01f);
    self->unk_1FC = 130;
    self->unk_1FA = 0;
    self->unk_210 = 0.0f;
    ZARInfo* zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 4, NULL);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 4));
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(2.0f);
}
}
