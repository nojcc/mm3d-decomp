/* armcc 5.04 b82 matched TU. */
/* FUN_0011e6b4 (0x11E6B4): shuts the application down. While D_00656B64.unk_0 is set, it first waits for a frame of
 * both screens (FUN_00137634) and calls FUN_001294b8; then it prepares to close (FUN_001246d8) and closes
 * (FUN_00124488) with no parameter. Callers: 0x110384, OptionsScreen_Update and 0x5B9014. Written from the game's
 * code. */
#include "global.h"
#include "sdk/applet.h"

extern "C" {

void FUN_0011e6b4(void) {
    if (D_00656B64.unk_0) {
        FUN_00137634(0x402);
        FUN_001294b8();
    }
    FUN_001246d8(false);
    FUN_00124488(NULL, 0, D_006A3DE0);
}
}
