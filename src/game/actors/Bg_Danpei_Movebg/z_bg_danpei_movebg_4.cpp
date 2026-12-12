/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c.
 * func_80AF71FC in its own unit, with its own copy of func_80AF705C, which the other units already inline.
 * The on-top checks are FUN_00486ee4 and FUN_004ec7dc, and the move callback is FUN_00289f84. When the path
 * has not ended and none of the on-top flags are set, the action, the speed and the backwards flag are
 * stored in that order. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

#define NA_SE_EV_PLATE_LIFT_LEVEL 0x1000359 // SFX_FLAG folded in

extern "C" {

s32 FUN_00289f84(PlayState* play, ActorPathing* actorPath); // 0x289F84, where mm passes MoveWithoutGravityReverse
s32 func_80AF6DE0(PlayState* play, ActorPathing* actorPathing);

static u16 func_80AF705C(BgDanpeiMovebg* self, u16 flags) {
    u16 newFlags = flags & ~(DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10);

    if (FUN_00486ee4(&self->dyna) && (self->flags & DANPEI_MOVEBG_FLAG_1)) {
        newFlags |= DANPEI_MOVEBG_FLAG_4;
    }
    if (FUN_004ec7dc(&self->dyna)) {
        if (gCommonData.save.playerForm == PLAYER_FORM_DEKU) {
            newFlags |= DANPEI_MOVEBG_FLAG_8;
        } else {
            newFlags |= DANPEI_MOVEBG_FLAG_10;
        }
    }
    return newFlags;
}

void func_80AF71FC(BgDanpeiMovebg* self, PlayState* play) {
    SubS_ActorPathing_Update(play, &self->actorPath, SubS_ActorPathing_ComputePointInfo, func_80AF6DE0, FUN_00289f84,
                             SubS_ActorPathing_SetNextPoint);
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_PLATE_LIFT_LEVEL);

    if (self->actorPath.flags & ACTOR_PATHING_REACHED_END_TEMPORARY) {
        if (self->flags & DANPEI_MOVEBG_FLAG_2) {
            self->flags &= ~DANPEI_MOVEBG_FLAG_2;
        }
        self->actionFunc = func_80AF72F8;
    } else {
        self->flags = func_80AF705C(self, self->flags);
        if ((self->flags & DANPEI_MOVEBG_FLAG_10) ||
            CHECK_FLAG_ALL(self->flags, DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8)) {
            self->actionFunc = func_80AF746C;
        } else if (!(self->flags & (DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10))) {
            self->actionFunc = func_80AF7354;
            self->dyna.actor.speed = 2.0f;
            self->actorPath.flags |= ACTOR_PATHING_MOVE_BACKWARDS;
        }
    }
}
}
