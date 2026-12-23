/* armcc 5.04 b82 matched TU. */
/* FUN_001ee4ec (0x1EE4EC): sets the door the camera is to look at, and goes to its setting. Written from the game's
 * code. */
#include "global.h"

extern "C" {

s32 FUN_001ee4ec(Camera* self, void* target, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
    if ((u16)self->setting == 8) {
        return 0;
    }
    self->doorActor = target;
    self->doorTimer1 = arg3;
    self->unk_008 = arg4;
    self->unk_00A = arg5;
    self->doorCsCamIndex = arg2;
    if (arg2 == -99) {
        Camera_ResetActionFuncState(self, self->mode);
        return -99;
    }
    if (arg2 == -1) {
        Camera_ChangeSettingFlags(self, 8, 0);
    } else if (arg2 == -2) {
        Camera_ChangeSettingFlags(self, 16, 0);
    } else {
        self->unk_16A = arg2;
        self->unk_164 = arg3;
        self->doorTimer2 = arg4 + arg5;
    }
    Camera_ResetActionFuncState(self, self->mode);
    return -1;
}
}
