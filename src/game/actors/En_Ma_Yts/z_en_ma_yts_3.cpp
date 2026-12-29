/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.c.
 * EnMaYts_Update is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Ma_Yts/z_en_ma_yts.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// Positions are copied through core registers.
// MM3D's: 30 frames a second in the blink timer. About 15 words off: the registers of the actor and of the eye's index
// (0x42D318).
static void EnMaYts_UpdateEyes(EnMaYts* self) {
    if (self->overrideEyeTexIndex != 0) {
        self->eyeTexIndex = self->overrideEyeTexIndex;
    } else if (DECR(self->blinkTimer) == 0) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex >= 3) {
            self->blinkTimer = FUN_001f7488(30, 30);
            self->eyeTexIndex = 0;
        }
    }
}

static void func_80B8D12C(EnMaYts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 trackingMode = (self->unk_F2E == 2) ? NPC_TRACKING_NONE : NPC_TRACKING_PLAYER_AUTO_TURN;

    if ((self->unk_F2E == 0) || (self->actor.parent == NULL)) {
        CopyVec3f(&self->interactInfo.trackPos, &player->actor.world.pos);
        self->interactInfo.trackPos.y -= -10.0f;
    } else {
        Math_Vec3f_StepTo(&self->interactInfo.trackPos, &self->actor.parent->world.pos, 8.0f);
        self->interactInfo.trackPos.y -= -10.0f;
    }

    FUN_0054abf8(&self->actor, &self->interactInfo, 0, trackingMode);
}

void EnMaYts_Update(Actor* thisx, PlayState* play) {
    EnMaYts* self = (EnMaYts*)thisx;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    FUN_004cfab0(&self->skelAnime);
    EnMaYts_UpdateEyes(self);
    func_80B8D12C(self, play);
}
#endif
}
