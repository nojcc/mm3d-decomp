/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_TG_Sw/z_tg_sw.c.
 * TGSw_Idle in its own unit so it does not reschedule TGSw_Die. */
#include "game/actors/TG_Sw/z_tg_sw.h"

extern "C" {

#ifdef NON_MATCHING
// 8 off, same size. 4.0f stays in s1 and the yaw scale in s0; the game keeps 4.0f in s0.
void TGSw_Idle(TGSw* self, PlayState* play) {
    f32 scaledAbsoluteRotZ;
    f32 scaledAbsoluteRotY;
    u8 playerImpactType;

    if (play->actorCtx.playerImpact.timer != 0) {
        scaledAbsoluteRotY = ABS_ALT(self->actor.world.rot.y) * 4.0f;
        scaledAbsoluteRotZ = ABS_ALT(self->actor.world.rot.z) * 4.0f;

        if ((scaledAbsoluteRotZ < self->actor.xzDistToPlayer) || (scaledAbsoluteRotY < self->actor.playerHeightRel)) {
            return;
        }
        playerImpactType = play->actorCtx.playerImpact.type;
        if ((playerImpactType == PLAYER_IMPACT_BONK) || (playerImpactType == PLAYER_IMPACT_GORON_GROUND_POUND)) {
            self->actionFunc = TGSw_Die;
        }
    }
}
#endif
}
