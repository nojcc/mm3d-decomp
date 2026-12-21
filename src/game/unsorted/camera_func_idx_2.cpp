/* armcc 5.04 b82 matched TU. */
/* FUN_0020bb28 (0x20BB28): the byte-identical copy of FUN_001ae1fc (camera_func_idx.cpp), the camera's function
 * index sCameraSettings[setting].cameraModes[mode].funcIdx (callers 0x1F8E28 and 0x4FD3A0). Written from the game's
 * code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" s32 FUN_0020bb28(Camera* camera) {
    return sCameraSettings[camera->setting].cameraModes[camera->mode].funcIdx;
}
