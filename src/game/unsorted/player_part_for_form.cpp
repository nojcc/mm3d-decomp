/* armcc 5.04 b82. */
/* FUN_0020aa38 is NON_MATCHING: see the comment on it. Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game loads the human array's value at +0x28 of the constants at 0x626438 (0x20AA48), and this file's
// constants hold only that value.
void FUN_0020aa38(Player* self, s32 part) {
    s32 humanParts[1] = { 0x13 };
    s32 fierceDeityParts[1] = { 0 };
    s32 goronParts[1] = { 0 };
    s32 zoraParts[1] = { 0 };
    s32 dekuParts[1] = { 0 };
    switch (self->transformation) {
        case PLAYER_FORM_FIERCE_DEITY:
            FUN_00219a34(self, part, fierceDeityParts, 1);
            break;
        case PLAYER_FORM_GORON:
            FUN_00219a34(self, part, goronParts, 1);
            break;
        case PLAYER_FORM_ZORA:
            FUN_00219a34(self, part, zoraParts, 1);
            break;
        case PLAYER_FORM_DEKU:
            FUN_00219a34(self, part, dekuParts, 1);
            break;
        case PLAYER_FORM_HUMAN:
            FUN_00219a34(self, part, humanParts, 1);
            break;
    }
}
#endif
}
