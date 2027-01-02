/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * func_80C0BFE8 (0x4AE9F0), with func_80C0C0F4 inlined. MM3D's func_80C0C0F4 plays no sound and changes no animation,
 * sets no switch flag, runs the talk's cutscene (unk_BC2) and goes on to FUN_003bba58 after setting its countdown and
 * unk_0294 (0x4AEB68, 0x4AEB80). It sets unk_02B4 only when the cutscene starts (0x4AEB64), not when it queues it
 * (0x4AEB78). The ocarina mode is ended and then FUN_001d8a2c(0) is called (0x4AEA90). */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

static void func_80C0C0F4(EnBsb* self, PlayState* play) {
    s32 i;

    self->actor.flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;
    self->unk_02A4 = 0;
    self->collider.elements[0].dim.modelSphere.radius = 40;
    self->collider.elements[0].dim.modelSphere.center.x = 1000;
    self->collider.elements[0].dim.modelSphere.center.y = 400;
    self->collider.base.colMaterial = COL_MATERIAL_NONE;

    for (i = 0; i < 7; i++) { // mm's colliderElements count
        self->collider.elements[i].base.elemMaterial = ELEM_MATERIAL_UNK0;
    }

    self->unk_02AE = false;

    if (!CutsceneManager_IsNext(self->unk_BC2, 0)) {
        CutsceneManager_Queue(self->unk_BC2, 1);
        self->unk_B6C = 10;
        self->unk_0294 = 30;
        self->actionFunc = FUN_003bba58;
    } else {
        CutsceneManager_StartWithPlayerCs(self->unk_BC2, &self->actor);
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->unk_02A4 = 1;
        self->unk_02B4 = 1;
        self->unk_B6C = 10;
        self->unk_0294 = 30;
        self->actionFunc = FUN_003bba58;
    }
}

void func_80C0BFE8(EnBsb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yaw = ABS_ALT((s16)(self->actor.yawTowardsPlayer - self->actor.shape.rot.y));

    if ((yaw < 0x4300) && !(self->actor.xzDistToPlayer > 300.0f)) {
        if (player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) {
            if (!self->playedSfx) {
                Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
                self->playedSfx = true;
            }
        } else {
            self->playedSfx = false;
        }

        if ((play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) && (play->msgCtx.lastPlayedSong == OCARINA_SONG_SONATA)) {
            play->msgCtx.ocarinaMode = OCARINA_MODE_END;
            FUN_001d8a2c(0);
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_BOSS);
            func_80C0C0F4(self, play);
        }
    }
}
}
