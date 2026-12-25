/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Y2shutter/z_obj_y2shutter.c:
 * ObjY2shutter_Init, the init slot of the actor's profile (0x68D0C4, actor 0x1BA). Body as mm's but for `this`, which
 * is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - ObjY2shutterInfo is mm's ShutterInfo (Door_Shutter has another). It holds the indices of the model and the
 *   collision header in the actor's object (func_003B9C2C and FUN_00334434) where mm's holds a display list and a
 *   header, and its timers are s16 (mm's u8) and 1.5 times mm's, for 30 frames a second.
 * - Init sets both doors' openTimer to 240, where mm's update sets them to 160 and a debug register's value.
 * - A door whose switch is already set starts open: raised by openedOffsetY, stationary, its timers started, with the
 *   stop sound of mm's update for the grated one.
 */
#include "game/actors/Obj_Y2shutter/z_obj_y2shutter.h"

extern "C" {

// mm's ShutterInfo.
typedef struct ObjY2shutterInfo {
    /* 0x00 */ s32 modelIndex;
    /* 0x04 */ s32 meshIndex;
    /* 0x08 */ f32 openedOffsetY;
    /* 0x0C */ f32 openVelocity;
    /* 0x10 */ f32 openAccel;
    /* 0x14 */ f32 closeVelocity;
    /* 0x18 */ f32 closeAccel;
    /* 0x1C */ s16 openStartSettleTimer;
    /* 0x1E */ s16 openEndAndCloseSettleTimer;
    /* 0x20 */ s16 openTimer;
} ObjY2shutterInfo; // size = 0x24

static ObjY2shutterInfo sShutterInfo[] = {
    { 2, 2, 120.0f, 20.0f, 3.0f, -20.0f, 3.0f, 6, 12, 240 },
    { 1, 3, 150.0f, 1.0f, 0.04f, -1.0f, 0.04f, 9, 18, 240 },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 800, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 800, ICHAIN_STOP),
};

void ObjY2shutter_Init(Actor* thisx, PlayState* play) {
    ObjY2shutterInfo* info = &sShutterInfo[OBJY2SHUTTER_GET_TYPE(thisx)];
    ObjY2shutter* self = (ObjY2shutter*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    sShutterInfo[0].openTimer = 240;
    sShutterInfo[1].openTimer = 240;
    self->model = func_003B9C2C(&self->dyna.actor, play, info->modelIndex, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, info->meshIndex));
    if (Flags_GetSwitch(play, OBJY2SHUTTER_GET_SWITCH_FLAG(thisx))) {
        thisx->world.pos.y = thisx->home.pos.y + info->openedOffsetY;
        thisx->velocity.y = 0.0f;
        self->isStationary = true;
        self->settleTimer = info->openEndAndCloseSettleTimer;
        if (OBJY2SHUTTER_GET_TYPE(thisx)) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_METALDOOR_STOP);
        }
        self->openTimer = info->openTimer;
    }
}
}
