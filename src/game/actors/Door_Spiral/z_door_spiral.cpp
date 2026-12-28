/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Spiral/z_door_spiral.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_809A2FF8 inlines
 * DoorSpiral_SetupAction, func_809A2EA0 and func_809A2E08 (static); MM3D's DoorSpiral_SetupAction does not clear
 * unk14A, and func_809A2E08 copies the player's position unchanged: mm adds arg2 to y, which its one caller passes
 * as 0.0f, and the game copies y through a core register like x and z.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Door_Spiral/z_door_spiral.h"

extern "C" {

static void DoorSpiral_SetupAction(DoorSpiral* self, DoorSpiralActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static f32 func_809A2E08(PlayState* play, DoorSpiral* self, f32 arg2, f32 arg3, f32 arg4) {
    Player* player = GET_PLAYER(play);
    Vec3f point;
    Vec3f offset;

    CopyF32(&point.x, &player->actor.world.pos.x);
    CopyF32(&point.y, &player->actor.world.pos.y);
    CopyF32(&point.z, &player->actor.world.pos.z);

    Actor_WorldToActorCoords(&self->actor, &offset, &point);

    if ((arg3 < fabsf(offset.x)) || (arg4 < fabsf(offset.y))) {
        return FLT_MAX;
    } else {
        return offset.z;
    }
}

static s32 func_809A2EA0(DoorSpiral* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!Player_InCsMode(play)) {
        SpiralInfo* spiralInfo = &sSpiralInfoTable[self->unk148];
        f32 temp_fv0 = func_809A2E08(play, self, 0.0f, spiralInfo->unk_0B, spiralInfo->unk_0C);

        if (fabsf(temp_fv0) < 64.0f) {
            s16 var_v0 = player->actor.shape.rot.y - self->actor.shape.rot.y;

            if (temp_fv0 > 0.0f) {
                var_v0 = 0x8000 - var_v0;
            }
            if (ABS_ALT(var_v0) < 0x3000) {
                return (temp_fv0 >= 0.0f) ? 1.0f : -1.0f;
            }
        }
    }
    return 0;
}

void func_809A2FF8(DoorSpiral* self, PlayState* play) {
    Player* player;
    u32 transitionId;

    if (self->shouldClimb) {
        DoorSpiral_SetupAction(self, func_809A3098);
    } else if (func_809A2EA0(self, play) != 0) {
        player = GET_PLAYER(play);
        player->doorType = PLAYER_DOORTYPE_STAIRCASE;
        player->doorDirection = self->direction;
        player->doorActor = &self->actor;
        transitionId = DOOR_GET_TRANSITION_ID(&self->actor);
        player->doorNext = (play->transitionActors.list[transitionId].params >> 0xA);
        func_80122F28(player);
    }
}
}
