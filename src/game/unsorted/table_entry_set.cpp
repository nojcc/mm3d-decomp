/* armcc 5.04 b82 matched TU. */
/* FUN_001b3ba4 (0x1B3BA4): sets the fade a sequence player starts when another stops (StopSequence); callers 0x120940,
 * 0x1918DC, FUN_00239034 and Audio_PlaySubBgm. FUN_005a9c80 (0x5A9C80): turns on the second of those two fades
 * (caller Audio_PlaySubBgm). Written from the game's code: no zeldaret counterpart. No assert string names the file,
 * so the name is a placeholder. */
#include "global.h"
#include "sound/seq_player_mgr.h"

void SeqPlayerMgr::FUN_001b3ba4(s32 stopped, s32 started, s32 frames, f32 volume) {
    fades[stopped][started][0].volume = volume;
    fades[stopped][started][0].frames = frames;
    fades[stopped][started][0].active = true;
}

void SeqPlayerMgr::FUN_005a9c80(s32 stopped, s32 started) {
    fades[stopped][started][1].active = true;
}
