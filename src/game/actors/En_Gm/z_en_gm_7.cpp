/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gm/z_en_gm.c.
 * func_8094EB1C, a message script callback. `this` is `self`. MM3D's:
 * - with one of the three flags set, it still goes on while unk_12CC has 0x20 and Link wears the Circus Leader's Mask
 *   (0x5175A8 to 0x5175C4)
 * - a turn gives up after 30 frames, mm's 20 (0x517634, 0x5176D4)
 * - the 0x20 bit of unk_3A4 is set before the yaw is stored (0x517658 to 0x517668)
 * - turning back also clears 0x4000 of unk_3A4 (0x5176F4), in a statement of its own before mm's
 *   `this->unk_3A4 &= ~0x20;`, which is unchanged (0x5176F8)
 * - EnGm_ChangeAnim's animations are numbers (mm's ENGM_ANIM_2 and ENGM_ANIM_1)
 * - mm's unused local `pad` is left out. */
#include "game/actors/En_Gm/z_en_gm.h"
#include "z3Dsave.h"

extern "C" {

s32 func_8094EB1C(Actor* thisx, PlayState* play) {
    EnGm* self = (EnGm*)thisx;
    s32 ret = false;
    s16 oldYaw;

    switch (self->unk_3E0) {
        case 0:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_1) ||
                CHECK_WEEKEVENTREG(WEEKEVENTREG_HELPED_GORMAN_DAY_2) || CHECK_WEEKEVENTREG(WEEKEVENTREG_75_02)) {
                if (!(gCommonData.save.unk_12CC & 0x20) || (Player_GetMask(play) != PLAYER_MASK_CIRCUS_LEADER)) {
                    ret = true;
                    break;
                }
            }
            Actor_PlaySfx(&self->actor, NA_SE_EV_CHAIR_ROLL);
            EnGm_ChangeAnim(self, play, 2);
            self->unk_3E2 = 0;
            self->unk_3E0++;
            FALLTHROUGH;
        case 1:
            oldYaw = self->actor.yawTowardsPlayer;
            self->unk_3E2++;
            if (((self->actor.shape.rot.y / 364) != (oldYaw / 364)) && (self->unk_3E2 < 30)) {
                Math_ApproachS(&self->actor.shape.rot.y, oldYaw, 3, 0x2AA8);
            } else {
                self->unk_3A4 |= 0x20;
                self->actor.shape.rot.y = oldYaw;
                self->unk_3E2 = 0;
                self->unk_3E0++;
                ret = true;
            }
            break;

        case 2:
            Actor_PlaySfx(&self->actor, NA_SE_EV_CHAIR_ROLL);
            self->unk_3E2 = 0;
            self->unk_3E0++;
            FALLTHROUGH;
        case 3:
            oldYaw = self->actor.world.rot.y;
            self->unk_3E2++;
            if (((self->actor.shape.rot.y / 364) != (oldYaw / 364)) && (self->unk_3E2 < 30)) {
                Math_ApproachS(&self->actor.shape.rot.y, oldYaw, 3, 0x2AA8);
                self->unk_3A4 &= ~0x4000;
                self->unk_3A4 &= ~0x20;
            } else {
                EnGm_ChangeAnim(self, play, 1);
                self->actor.shape.rot.y = oldYaw;
                self->unk_3E2 = 0;
                self->unk_3E0++;
                ret = true;
            }
            break;
    }
    return ret;
}
}
