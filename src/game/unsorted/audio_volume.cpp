/* armcc 5.04 b82 matched TU. */
/* The Adjust Volume option (docs/ui.md). No assert string names the file, so the name is a placeholder. No
 * zeldaret counterpart: mm has no volume setting.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// The game loads the volume with one `ldr r0, [sp, r4, lsl #2]` after the manager's address; armcc first builds
// the element's address (mov, add) and loads it through that, both with CopyF32 and with a plain assignment (VFP).
void Audio_SetVolumeSetting(s32 setting) {
    f32 volumes[] = { 0.8f, 1.0f, 1.2f };

    if (setting < 0) {
        setting = 0;
    } else if (setting > 2) {
        setting = 2;
    }
    CopyF32(&SfxPlayMgr::Get().volume, &volumes[setting]);
}
#endif
}
