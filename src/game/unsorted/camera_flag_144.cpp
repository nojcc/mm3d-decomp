/* armcc 5.04 b82 matched TU. */
/* FUN_001c1104 clears bit 2 of Camera.unk_144, a Grezzo flag word (FUN_001c10f0 sets the bit); its caller at 0x1AD620
 * passes CutsceneCamera.camera. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" void FUN_001c1104(Camera* camera) {
    camera->unk_144 &= ~4;
}
