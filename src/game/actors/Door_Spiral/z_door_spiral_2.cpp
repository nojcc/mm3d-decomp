/* armcc 5.04 b82. DoorSpiral_Init is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Spiral/z_door_spiral.c:
 * DoorSpiral_Init. Its own file, so z_door_spiral.cpp's DoorSpiral_SetupAction stays inlined there. Its own
 * static copies of func_809A2BF8 and DoorSpiral_SetupAction, which MM3D inlines; this SetupAction does not
 * clear unk14A. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. The scene id is
 * play->sceneNum and the door list is play->transitionActors.list. */
#include "game/actors/Door_Spiral/z_door_spiral.h"

extern "C" {

typedef struct {
    /* 0x0 */ s16 objectId;
    /* 0x2 */ u8 index;
} SpiralObjectInfo; // size = 0x4

typedef struct {
    /* 0x0 */ s16 sceneId;
    /* 0x2 */ u8 index;
} SpiralSceneInfo; // size = 0x4

extern SpiralObjectInfo sDoorSpiralObjectInfo[];
extern SpiralSceneInfo sDoorSpiralSceneInfo[7];
extern InitChainEntry sDoorSpiralInitChain[];

#ifdef NON_MATCHING
// The room test falls through into the body and branches to Actor_Kill at the end. The game branches over a
// tail call to Actor_Kill. Reversing the comparison does not change that.
static void DoorSpiral_SetupAction(DoorSpiral* self, DoorSpiralActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static u8 func_809A2BF8(PlayState* play) {
    SpiralSceneInfo* spiralSceneInfo = sDoorSpiralSceneInfo;
    s32 i;
    u8 index;

    for (i = 0; i < ARRAY_COUNT(sDoorSpiralSceneInfo); i++) {
        if (play->sceneNum == spiralSceneInfo->sceneId) {
            break;
        }
        spiralSceneInfo++;
    }
    if (i < ARRAY_COUNT(sDoorSpiralSceneInfo)) {
        index = spiralSceneInfo->index;
    } else {
        index = (Object_GetSlot(&play->objectCtx, GAMEPLAY_DANGEON_KEEP) > OBJECT_SLOT_NONE) ? 1 : 0;
    }
    return index;
}

void DoorSpiral_Init(Actor* thisx, PlayState* play) {
    DoorSpiral* self = (DoorSpiral*)thisx;
    s32 transitionId = DOOR_GET_TRANSITION_ID(thisx);
    s8 objectSlot;

    if (self->actor.room != play->transitionActors.list[transitionId].sides[0].room) {
        Actor_Kill(&self->actor);
        return;
    }
    Actor_ProcessInitChain(&self->actor, sDoorSpiralInitChain);
    self->type = DOORSPIRAL_GET_TYPE(thisx);
    self->direction = DOORSPIRAL_GET_DIRECTION(thisx);
    self->unk147 = func_809A2BF8(play);
    objectSlot = Object_GetSlot(&play->objectCtx, sDoorSpiralObjectInfo[self->unk147].objectId);
    self->objectSlot = objectSlot;
    if (objectSlot <= OBJECT_SLOT_NONE) {
        Actor_Kill(&self->actor);
        return;
    }
    DoorSpiral_SetupAction(self, func_809A2DB0);
    Actor_SetFocus(&self->actor, 60.0f);
}
#endif
}
