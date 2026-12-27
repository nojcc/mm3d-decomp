/* armcc 5.04 b82. FUN_005c71b8 is NON_MATCHING: see the comment on it. */
/* FUN_005c71b8 (0x5C71B8): FUN_00151994 on the list at 0x7C16E0, by 0x1000. Written from the game's code. */
#include "grezzo/locked_list.h"

#ifdef NON_MATCHING
// About 2 words off. It matches with the list taken through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
extern "C" void* FUN_005c71b8(void* node, u32 size) {
    return FUN_00151994(&D_007C16E0, node, size, 0x1000);
}
#endif
