/* armcc 5.04 b82 matched TU. */
/* FUN_001ae1fc (0x1AE1FC): the camera's function index, sCameraSettings[setting].cameraModes[mode].funcIdx, the one
 * Camera_Update runs (callers 0x2229BC, 0x309E28, 0x5667F4). The game has a byte-identical copy at 0x20BB28, so the
 * name is FUN_. Written from the game's code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" s32 FUN_001ae1fc(Camera* camera) {
    return sCameraSettings[camera->setting].cameraModes[camera->mode].funcIdx;
}
