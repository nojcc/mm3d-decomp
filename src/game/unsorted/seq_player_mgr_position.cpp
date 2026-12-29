/* armcc 5.04 b82 matched TU. */
/* SeqPlayerMgr::FUN_005a9954 (0x5A9954): the position FUN_00180404 gives for the sound of a handle, or -1 when it has
 * none. Written from the game's code.
 * FUN_005a9c9c (0x5A9C9C): whether the fanfare's position is 0 or in one of four windows of the same length; what the
 * windows are is not known. */
#include "global.h"
#include "unk_1b38e8.h"
#include "sound/seq_player_mgr.h"

s32 SeqPlayerMgr::FUN_005a9954(s32 index) {
    Unk1B38E8Link link(&handles[index]);

    return link.object != NULL ? FUN_00180404(link.object) : -1;
}

#ifdef NON_MATCHING
// 6 words off: the game loads the ends of the first three windows into r0 (0x5A9CD8).
static inline bool IsInWindow(s32 position, s32 start) {
    return position >= start && position <= start + 15772;
}

s32 SeqPlayerMgr::FUN_005a9c9c(void) {
    s32 position = FUN_005a9954(SEQ_PLAYER_FANFARE);

    if (position == 0 || IsInWindow(position, 126568) || IsInWindow(position, 252750) || IsInWindow(position, 378984) ||
        IsInWindow(position, 505421)) {
        return 1;
    }
    return 0;
}
#endif
