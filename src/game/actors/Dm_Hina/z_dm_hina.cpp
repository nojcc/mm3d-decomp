/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Hina/z_dm_hina.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's bob: it reads the
 * actor's own frameCount where mm reads play->gameplayFrames, and steps 0x4B0 a frame where mm's steps 0x708 (20
 * to 30 frames a second). */
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

void func_80A1F470(DmHina* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToF(&self->unk148, 0.6f, 0.5f, 0.05f, 0.001f);
    self->unk154 = Math_SinS(self->frameCount * 0x4B0) * 8.0f;
    if ((player->stateFlags1 & PLAYER_STATE1_400) && (self->actor.xzDistToPlayer < 80.0f)) {
        self->isDrawn = false;
        self->unk154 = 0.0f;
        self->actor.world.pos.y += 40.0f;
        self->actionFunc = func_80A1F56C;
    }
}
}
