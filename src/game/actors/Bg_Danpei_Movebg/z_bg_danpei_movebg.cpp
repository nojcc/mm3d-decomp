/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. func_80AF7354 inlines func_80AF705C. The on-top checks are
 * FUN_00486ee4 and FUN_004ec7dc, the move callback is FUN_00289f84, and the reached-end speed store
 * comes before the flag clears. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

#define NA_SE_EV_PLATE_LIFT_LEVEL 0x1000359 // SFX_FLAG folded in

s32 FUN_00289f84(PlayState* play, ActorPathing* actorPath); // 0x289F84, where mm passes MoveWithoutGravityReverse

s32 func_80AF6DE0(PlayState* self, ActorPathing* actorPathing) {
    Actor* actor = actorPathing->actor;
    s32 ret = false;

    if (actorPathing->distSqToCurPoint < SQ(actor->speed)) {
        ret = true;
    } else {
        actor->world.rot.x = actorPathing->rotToCurPoint.x;
        actor->world.rot.y = actorPathing->rotToCurPoint.y;
    }
    return ret;
}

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

void func_80AF7354(BgDanpeiMovebg* self, PlayState* play) {
    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_PLATE_LIFT_LEVEL);
    self->flags = func_80AF705C(self, self->flags);
    SubS_ActorPathing_Update(play, &self->actorPath, SubS_ActorPathing_ComputePointInfo, func_80AF6DE0, FUN_00289f84,
                             SubS_ActorPathing_SetNextPoint);

    if ((self->flags & DANPEI_MOVEBG_FLAG_10) ||
        CHECK_FLAG_ALL(self->flags, DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8)) {
        self->actionFunc = func_80AF746C;
    } else if ((self->flags & (DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8)) &&
               !CHECK_FLAG_ALL(self->flags, DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8)) {
        self->actorPath.flags &= ~ACTOR_PATHING_MOVE_BACKWARDS;
        self->dyna.actor.speed = 1.0f;
        if (self->flags & DANPEI_MOVEBG_FLAG_4) {
            self->flags |= DANPEI_MOVEBG_FLAG_2;
        }
        self->actionFunc = func_80AF71FC;
    }

    if (self->actorPath.flags & ACTOR_PATHING_REACHED_END_TEMPORARY) {
        self->dyna.actor.speed = 1.0f;
        self->actorPath.flags &= ~ACTOR_PATHING_MOVE_BACKWARDS;
        self->flags &= ~DANPEI_MOVEBG_FLAG_2;
        self->actionFunc = func_80AF70FC;
    }
}

void BgDanpeiMovebg_Update(Actor* thisx, PlayState* play) {
    BgDanpeiMovebg* self = (BgDanpeiMovebg*)thisx;

    self->actionFunc(self, play);
    self->prevFlags = self->flags;
    self->flags &= ~DANPEI_MOVEBG_FLAG_1;
}
}
