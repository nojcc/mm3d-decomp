/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Ana/z_door_ana.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). DoorAna_SetupAction is static: MM3D
 * inlines it. */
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
static void DoorAna_SetupAction(DoorAna* self, DoorAnaActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void DoorAna_WaitClosed(DoorAna* self, PlayState* play) {
    s32 grottoIsOpen = false;
    u32 grottoType = DOORANA_GET_TYPE(&self->actor);

    if (grottoType == DOORANA_TYPE_HIDDEN_STORMS) {
        //! @bug Implementation from OoT is not updated for MM, grotto does not open on Song of Storms
        if (self->actor.xyzDistToPlayerSq < SQ(200.0f) && CutsceneFlags_Get(play, 5)) {
            grottoIsOpen = true;
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update OFF
        }

    } else {
        if (self->bombCollider.base.acFlags & AC_HIT) { // bomb collision
            grottoIsOpen = true;
            Collider_DestroyCylinder(play, &self->bombCollider);

        } else {
            Collider_UpdateCylinder(&self->actor, &self->bombCollider);
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->bombCollider.base);
        }
    }

    if (grottoIsOpen) {
        DOORANA_SET_TYPE(&self->actor, DOORANA_TYPE_VISIBLE);
        DoorAna_SetupAction(self, DoorAna_WaitOpen);
        Audio_PlaySfx(NA_SE_SY_CORRECT_CHIME);
    }

    Actor_SetClosestSecretDistance(&self->actor, play);
}
}
