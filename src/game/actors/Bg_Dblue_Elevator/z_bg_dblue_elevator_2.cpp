/* armcc 5.04 b82 matched TU. BgDblueElevator_Init is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Elevator/z_bg_dblue_elevator.c.
 * BgDblueElevator_Init and BgDblueElevator_Pause, in their own unit. MM3D's: the model is FUN_001f4fec index 0 and the
 * mesh is FUN_00334434 index 0. The water-box check and
 * BgDblueElevator_SetupWaitActivation are inlined; Init inlines BgDblueElevator_SetupMove too, and Pause calls it
 * (0x583890). The wait is 90 frames (0x583894),
 * where mm waits 60. */
#include "game/actors/Bg_Dblue_Elevator/z_bg_dblue_elevator.h"

extern "C" {

static void BgDblueElevator_CheckWaterBoxInfo(BgDblueElevator* self, PlayState* play) {
    WaterBox* waterBox;
    s32 bgId;

    self->isWithinWaterBoxXZ =
        BgCheck_GetWaterSurface(play, &play->colCtx, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.z,
                                &self->waterSurfacePosY, &waterBox, &bgId);
}

static void BgDblueElevator_SetupWaitActivation(BgDblueElevator* self) {
    self->activationTimer = 90;
    self->actionFunc = BgDblueElevator_WaitActivation;
}

static void BgDblueElevator_SetupMoveInline(BgDblueElevator* self) {
    self->actionFunc = BgDblueElevator_Move;
    self->posStep = 0.0f;
}

#ifdef NON_MATCHING
// 9 off, same length. The prologue saves play before the actor, so the index is built in r1 where the
// game builds it in r0. From the init chain on, the bytes match.
void BgDblueElevator_Init(Actor* thisx, PlayState* play) {
    BgDblueElevator* self = (BgDblueElevator*)thisx;
    s32 index = BG_DBLUE_ELEVATOR_GET_INDEX(&self->dyna.actor);
    BgDblueElevatorStruct1* ptr = &sBgDblueElevatorData.entries[index];
    s32 waterFlow;

    Actor_ProcessInitChain(&self->dyna.actor, &sBgDblueElevatorData.chain);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, NULL);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    waterFlow = ptr->getWaterFlow(self, play);
    if (waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_REVERSED) {
        self->direction = -ptr->initialDirection;
    } else {
        self->direction = ptr->initialDirection;
    }
    BgDblueElevator_CheckWaterBoxInfo(self, play);
    if ((waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED) ||
        (waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS)) {
        BgDblueElevator_SetupWaitActivation(self);
    } else {
        BgDblueElevator_SetupMoveInline(self);
    }
}
#endif

void BgDblueElevator_Pause(BgDblueElevator* self, PlayState* play) {
    s32 waterFlow;
    s32 index = BG_DBLUE_ELEVATOR_GET_INDEX(&self->dyna.actor);

    waterFlow = sBgDblueElevatorData.entries[index].getWaterFlow(self, play);
    if ((waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_STOPPED) ||
        (waterFlow == BG_DBLUE_ELEVATOR_WATER_FLOW_BOTH_DIRECTIONS)) {
        BgDblueElevator_SetupWaitActivation(self);
    } else {
        self->pauseTimer--;
        if (self->pauseTimer <= 0) {
            BgDblueElevator_SetupMove(self);
        }
    }
}
}
