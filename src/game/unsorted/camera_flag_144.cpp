/* armcc 5.04 b82 matched TU. */
/* FUN_001c10f0 (0x1C10F0) sets bit 2 of Camera.unk_144, a Grezzo flag word, and FUN_001c1104 (0x1C1104) clears it. The
 * song effects' actors (Oceff_Wipe and the others) clear it when they start and set it again when they end. Written
 * from the game's code; no assert string names the file.
 * FUN_0061c1bc (0x61C1BC) sets or clears bit 4 of the same word, if there is a camera, and FUN_0061c1e0 (0x61C1E0)
 * bit 5, without that test. */
#include "global.h"

extern "C" {

void FUN_001c10f0(Camera* camera) {
    camera->unk_144 |= 4;
}

void FUN_001c1104(Camera* camera) {
    camera->unk_144 &= ~4;
}

void FUN_0061c1bc(Camera* camera, s32 set) {
    if (camera != NULL) {
        if (set) {
            camera->unk_144 |= 0x10;
        } else {
            camera->unk_144 &= ~0x10;
        }
    }
}

void FUN_0061c1e0(Camera* camera, s32 set) {
    if (set) {
        camera->unk_144 |= 0x20;
    } else {
        camera->unk_144 &= ~0x20;
    }
}
}
