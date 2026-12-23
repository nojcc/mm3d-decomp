/* armcc 5.04 b82 matched TU. */
/* FUN_004c8100 (0x4C8100): sets up its scale, collider, shadow and model. Written from the game's code. */
#include "game/actors/Item_B_Heart/z_item_b_heart.h"

typedef void (*Unk4C8100ActionFunc)(struct Unk4C8100* self, PlayState* play);

typedef struct Unk4C8100 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ Unk4C8100ActionFunc actionFunc;
    /* 0x254 */ Unk4C8100ActionFunc drawFunc;
    /* 0x258 */ char unk_258[0x8];
    /* 0x260 */ void* model;
} Unk4C8100;

extern "C" {

void FUN_004c8100(Unk4C8100* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_0065DAC0);
    self->actor.shape.rot.y = self->actor.world.rot.y = Rand_Next() >> 16;
    self->actor.terminalVelocity = -200.0f;
    Actor_SetScale(&self->actor, D_0065DA68);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_0065DA74);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &D_0065DA6C);
    self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
    self->actor.shape.shadowScale = 23.0f;
    self->actor.shape.yOffset = 1100.0f;
    self->model = func_003B9C2C(&self->actor, play, 0, 1);
    self->actionFunc = FUN_00528848;
    self->drawFunc = (Unk4C8100ActionFunc)FUN_00508664;
}
}
