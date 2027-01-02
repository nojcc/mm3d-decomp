/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00235c3c (0x235C3C) is mm's Player_Action_16, unchanged. `this` is `self`. FUN_001dde28 is where mm has
 * Player_TryActionHandlerList, FUN_0022df90 func_8083A794 and FUN_002265d0 func_80836988. */
#include "global.h"
#include "z3Dplayer.h"

extern "C" {

void FUN_00235c3c(Player* self, PlayState* play) {
    s32 animFinished = PlayerAnimation_Update(play, &self->skelAnime);
    f32 speedTarget;
    s16 yawTarget;

    Player_DecelerateToZero(self);

    if (FUN_001dde28(play, self, DAT_0068d5e0, true)) {
        return;
    }

    Player_GetMovementSpeedAndYaw(self, &speedTarget, &yawTarget, SPEED_MODE_LINEAR, play);

    if (self->speedXZ == 0.0f) {
        self->yaw = self->actor.shape.rot.y;
        if (func_8083E404(self, speedTarget, yawTarget) > 0) {
            FUN_0022df90(self, play);
        } else if ((speedTarget != 0.0f) || animFinished) {
            FUN_002265d0(self, play);
        }
    }
}
}
