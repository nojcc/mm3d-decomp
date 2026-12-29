/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_elf_message.c.
 * QuestHint_GetTatlTextId, the text id of Tatl's hint. MM3D differs:
 * - the inventory is read through func_001F3D5C where mm has INV_CONTENT (0x333D2C, 0x333E00);
 * - the day is tested as less than 1, where mm has <= 0 (0x333D5C);
 * - mm's INV_CONTENT(ITEM_DEED_LAND) == ITEM_DEED_LAND is the flag for receiving the land title deed (0x333DB4). */
#include "global.h"
#include "z3Ditem.h"

extern "C" {

u16 QuestHint_GetTatlTextId(PlayState* play) {
    if (func_001F3D5C(ITEM_OCARINA) == ITEM_OCARINA) {
        return 0;
    }

    if (CURRENT_DAY < 1) {
        return 0;
    }

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(88, 0x20))) {
        return 0;
    }

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(79, 0x10))) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLOCK_TOWER_OPENED)) {
            return 0;
        }

        return 0x224;
    }

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_08_80)) {
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(9, 0x01))) {
            return 0x21E;
        }

        if (play->sceneNum == SCENE_YOUSEI_IZUMI) {
            return 0;
        }

        return 0x21D;
    }

    if (gCommonData.save.magicAcquired != true) {
        return 0x21F;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_LAND_TITLE_DEED)) {
        if (play->sceneNum != SCENE_OKUJOU) {
            return 0x244;
        }

        return 0;
    }

    if (func_001F3D5C(ITEM_MOONS_TEAR) == ITEM_MOONS_TEAR) {
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(86, 0x04))) {
            return 0x242;
        }

        return 0x243;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_74_20)) {
        return 0x223;
    }

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(73, 0x80))) {
        return 0x222;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_20)) {
        return 0x221;
    }

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(77, 0x02))) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10)) {
            return 0x240;
        }

        return 0x241;
    }

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(86, 0x02)) || CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(73, 0x40))) {
        return 0x23F;
    }

    return 0x220;
}
}
