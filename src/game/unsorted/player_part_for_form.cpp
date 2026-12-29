/* armcc 5.04 b82. */
/* FUN_0020aa38 and FUN_0020aad4 are NON_MATCHING: see the comments on them. Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off: the constants' address. The game loads 0x626438, 0x14 bytes before this function's tables, as seven
// other functions do that are not in this file.
void FUN_0020aad4(Player* self, s32 part) {
    s32 humanParts[1] = { -1 };
    s32 fierceDeityParts[1] = { -1 };
    s32 goronParts[1] = { 3 };
    s32 zoraParts[1] = { 3 };
    s32 dekuParts[1] = { 2 };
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
