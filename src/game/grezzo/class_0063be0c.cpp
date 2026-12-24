/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63BE0C (include/grezzo/class_0063be0c.h): slot 14. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063be0c.h"

#ifdef NON_MATCHING
// 7 words off, order only: the game loads unk_40 and adds the table before it loads unk_3C; armcc loads unk_3C first
// (with writeback), in the integer, typed-pointer and inline-getter forms alike.
Unk63BE0CBlock* Unk63BE0C::FUN_00610980() {
    return &((Unk63BE0CBlock*)((u32*)(((u32)unk_40 + 3) & ~3) + FUN_006107ac()))[unk_3C];
}
#endif
