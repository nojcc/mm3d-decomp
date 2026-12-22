/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Keikoku_Saku/z_bg_keikoku_saku.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the home position added
 * before the BREG offset, the other way round from mm. BgKeikokuSaku_Init makes the model with
 * FUN_001f4fec(actor, play, &model, 0, NULL) and loads the collision through FUN_00334434(actor, play, 0)
 * into CollisionHeader_GetVirtual. */
#include "game/actors/Bg_Keikoku_Saku/z_bg_keikoku_saku.h"

extern "C" {

void BgKeikokuSaku_Init(Actor* thisx, PlayState* play) {
    BgKeikokuSaku* self = (BgKeikokuSaku*)thisx;
    CollisionHeader* colHeader = NULL;

    DynaPolyActor_Init(&self->dyna, 0);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, NULL);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 0), &colHeader);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    self->switchFlag = BGKEIKOKUSAKU_GET_SWITCH_FLAG(thisx);
    if (Flags_GetSwitch(play, self->switchFlag)) {
        self->dyna.actor.world.pos.z = 2659.0f;
    } else {
        self->actionFunc = func_80A5389C;
    }
}

void BgKeikokuSaku_Update(Actor* thisx, PlayState* play) {
    BgKeikokuSaku* self = (BgKeikokuSaku*)thisx;

    if (self->timer) {
        self->timer--;
    }
    self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x + BREG(5);
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + BREG(6);
    self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + BREG(7);
    self->dyna.actor.scale.x = (BREG(10) / 1000.0f) + 0.1f;
    self->dyna.actor.scale.y = (BREG(11) / 1000.0f) + 0.1f;
    self->dyna.actor.scale.z = (BREG(12) / 1000.0f) + 0.1f;
    self->actionFunc(self, play);
}

// 0x4D613C, mm's BgKeikokuSaku_Draw by the draw slot of the actor's profile (0x65DB48): draws the model with a
// copy of the actor's matrix.
void FUN_004d613c(Actor* thisx, PlayState* play) {
    BgKeikokuSaku* self = (BgKeikokuSaku*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
