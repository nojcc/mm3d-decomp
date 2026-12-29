/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00502a3c (0x502A3C): sets bits of D_006890F4's flags[4] by switch 0x34 and by how many of the map's
 * chests are unopened. Written from the game's code; its second and third arguments are not used. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 85 words off: the game does not load the flags again after each store.
void FUN_00502a3c(void* a, void* b, void* c) {
    PlayState* play = (PlayState*)a;

    D_006890F4.flags[4].unk_1 |= 1;
    D_006890F4.flags[4].unk_2 |= 1;
    D_006890F4.flags[4].unk_3 |= 1;
    D_006890F4.flags[4].unk_4 |= 1;

    if (Flags_GetSwitch(play, 0x34)) {
        D_006890F4.flags[4].unk_1 |= 2;
        D_006890F4.flags[4].unk_2 |= 2;

        switch (FUN_005bfb38(play)) {
            case 0:
                D_006890F4.flags[4].unk_3 = (D_006890F4.flags[4].unk_3 & ~0xC) | 2;
                D_006890F4.flags[4].unk_4 = (D_006890F4.flags[4].unk_4 & ~0xC) | 2;
                break;
            case 1:
                D_006890F4.flags[4].unk_3 = (D_006890F4.flags[4].unk_3 & ~0xA) | 4;
                D_006890F4.flags[4].unk_4 = (D_006890F4.flags[4].unk_4 & ~0xC) | 2;
                break;
            case 2:
                D_006890F4.flags[4].unk_3 = (D_006890F4.flags[4].unk_3 & ~0xA) | 4;
                D_006890F4.flags[4].unk_4 = (D_006890F4.flags[4].unk_4 & ~0xA) | 4;
                break;
            case 3:
                D_006890F4.flags[4].unk_3 = (D_006890F4.flags[4].unk_3 & ~6) | 8;
                D_006890F4.flags[4].unk_4 = (D_006890F4.flags[4].unk_4 & ~0xA) | 4;
                break;
            default:
                D_006890F4.flags[4].unk_3 = (D_006890F4.flags[4].unk_3 & ~6) | 8;
                D_006890F4.flags[4].unk_4 = (D_006890F4.flags[4].unk_4 & ~6) | 8;
                break;
        }
    } else {
        D_006890F4.flags[4].unk_1 &= ~2;
        D_006890F4.flags[4].unk_2 &= ~2;
        D_006890F4.flags[4].unk_3 &= ~0xE;
        D_006890F4.flags[4].unk_4 &= ~0xE;
    }
}
#endif
}
