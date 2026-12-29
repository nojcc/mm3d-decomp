/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_In/z_en_in.c.
 * func_808F3DD4 (0x24A7CC), which func_808F5728 calls at 0x3B9C10. `this` is `self`, and mm's unk4AC is unkF74.
 * MM3D's differences from mm:
 * - with flag 0x8 of unkF74 set and ITEM_OBABA_DRINK bottled, the text is 0x3558 (0x24A7D4-0x24A7F8);
 * - with the circus leader's mask on, WEEKEVENTREG_132_02 set, PLAYER_STATE1_800000 clear and day 2
 *   (0x24A840-0x24A86C), the texts are: 0x34AF if 63_40 is set and flag 0x8 of unkF74 is clear (0x24A890); else 0x3557
 *   for 132_08 (0x24A8A8); else 0x355D for 132_80 before 6:00 or after 12:00 (0x24A8B4); else 0x3563 for 133_01 and
 *   0x354E without it (0x24A8D0).
 * func_808F33B8 is static, as MM3D inlines it. Its day and both time bounds are one && chain, where mm brackets the two
 * bounds: the game compares each bound (0x24A9C4-0x24A9CC, and 0x2E0554-0x2E055C in its other copy), and mm writes the
 * same window as one chain in z_bg_umajump.c (func_8091A5A0). */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

static s32 func_808F33B8(void) {
    s32 ret =
        (((gCommonData.save.day == 1) && (CURRENT_TIME >= CLOCK_TIME(5, 30)) && (CURRENT_TIME <= CLOCK_TIME(6, 0))) ||
         (gCommonData.save.day >= 2)) &&
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS);

    return ret;
}

u16 func_808F3DD4(PlayState* play, EnIn* self, u32 arg2) {
    u16 textId = 0;

    if ((self->unkF74 & 8) && Inventory_HasItemInBottle(ITEM_OBABA_DRINK)) {
        textId = 0x3558;
        return textId;
    }

    if (Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER) {
        Player* player = GET_PLAYER(play);

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_132_02) && !(player->stateFlags1 & PLAYER_STATE1_800000) &&
            (gCommonData.save.day == 2)) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_63_40) && !(self->unkF74 & 8)) {
                textId = 0x34AF;
            } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_132_08)) {
                textId = 0x3557;
            } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_132_80) &&
                       ((CURRENT_TIME < CLOCK_TIME(6, 0)) || (CURRENT_TIME > CLOCK_TIME(12, 0)))) {
                textId = 0x355D;
            } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_133_01)) {
                textId = 0x3563;
            } else {
                textId = 0x354E;
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_63_40)) {
            textId = 0x34A9;
        } else if (self->unkF74 & 8) {
            textId = 0x34B1;
        } else {
            textId = 0x34AF;
        }
        return textId;
    }

    switch (arg2) {
        case 0:
            if ((GET_PLAYER_FORM == PLAYER_FORM_ZORA) || (GET_PLAYER_FORM == PLAYER_FORM_GORON)) {
                textId = 0x345C;
            } else if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
                textId = 0x3460;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_15_08)) {
                textId = 0x3458;
            } else {
                textId = 0x345B;
            }
            break;

        case 1:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_15_10)) {
                textId = 0x3463;
            } else {
                textId = 0x346B;
            }
            break;

        case 3:
            if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
                textId = 0x3485;
            } else if ((GET_PLAYER_FORM == PLAYER_FORM_ZORA) || (GET_PLAYER_FORM == PLAYER_FORM_GORON)) {
                textId = 0x3484;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_56_04)) {
                textId = 0x346D;
            } else {
                textId = 0x3482;
            }
            break;

        case 4:
            if ((GET_PLAYER_FORM == PLAYER_FORM_ZORA) || (GET_PLAYER_FORM == PLAYER_FORM_GORON)) {
                textId = 0x348A;
            } else if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
                textId = 0x348B;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_16_01)) {
                textId = 0x3486;
            } else {
                textId = 0x3489;
            }
            break;

        case 5:
            if (func_808F33B8()) {
                textId = 0x34B3;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_16_02)) {
                textId = 0x348E;
            } else {
                textId = 0x3493;
            }
            break;

        case 7:
            if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
                textId = 0x34A8;
            } else if ((GET_PLAYER_FORM == PLAYER_FORM_ZORA) || (GET_PLAYER_FORM == PLAYER_FORM_GORON)) {
                textId = 0x34A7;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_16_04)) {
                textId = 0x3495;
            } else {
                textId = 0x34A5;
            }
            break;

        default:
            break;
    }
    if (textId == 0) {
        textId = 1;
    }
    return textId;
}
}
