/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Ana/z_door_ana.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). */
#include "game/actors/Door_Ana/z_door_ana.h"

extern "C" {

void DoorAna_GrabLink(DoorAna* self, PlayState* play) {
    Player* player;
    s8 pad[2];

    if (CutsceneManager_GetCurrentCsId() != self->actor.csId) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }

    if ((self->actor.playerHeightRel <= 0.0f) && (self->actor.xzDistToPlayer > 20.0f)) {
        player = GET_PLAYER(play);
        player->actor.world.pos.x = self->actor.world.pos.x + Math_SinS(self->actor.yawTowardsPlayer) * 20.0f;
        player->actor.world.pos.z = self->actor.world.pos.z + Math_CosS(self->actor.yawTowardsPlayer) * 20.0f;
    }
}
}
