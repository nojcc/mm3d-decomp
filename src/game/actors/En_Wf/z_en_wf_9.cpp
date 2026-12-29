/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * func_80992068 at 30 frames a second. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

#ifdef NON_MATCHING
// 49 words off: the game saves one more float register (0x27CE44).
void func_80992068(EnWf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 sp28;
    s16 sp26;

    sp26 = BINANG_SUB(player->actor.shape.rot.y, self->actor.shape.rot.y);
    sp28 = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y));

    if (FUN_004cfab0(&self->skelAnime)) {
        if (!Actor_IsFacingPlayer(&self->actor, 0x1554)) {
            FUN_0030b5d0(self);
            self->unk_2A0 = (s32)Rand_ZeroFloat(5.0f) + 5;
            if (sp28 > 0x32C8) {
                self->unk_298 = 45;
            }
        } else if ((Rand_ZeroOne() > 0.7f) || (self->actor.xzDistToPlayer >= 120.0f)) {
            FUN_0030b5d0(self);
            self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(5.0f) + 5) * 3.0f / 2.0f + 0.5f;
        } else {
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            if (Rand_ZeroOne() > 0.7f) {
                func_80992A74(self, play);
            } else if (ABS_ALT(sp26) < 0x2711) {
                if (sp28 > 0x3E80) {
                    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
                    func_80991948(self);
                } else {
                    func_80990948(play, self, true);
                }
            } else {
                func_80991948(self);
            }
        }
    }
}
#endif
}
