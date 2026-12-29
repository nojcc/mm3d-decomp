/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Js/z_en_js.c.
 * EnJs_GetRemainingMasks, unchanged; func_001F3D5C stands where mm has INV_CONTENT. */
#include "game/actors/En_Js/z_en_js.h"

extern "C" {

s32 EnJs_GetRemainingMasks(void) {
    s32 count = 0;

    if (func_001F3D5C(ITEM_MASK_TRUTH) == ITEM_MASK_TRUTH) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_KAFEIS_MASK) == ITEM_MASK_KAFEIS_MASK) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_ALL_NIGHT) == ITEM_MASK_ALL_NIGHT) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_BUNNY) == ITEM_MASK_BUNNY) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_KEATON) == ITEM_MASK_KEATON) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_GARO) == ITEM_MASK_GARO) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_ROMANI) == ITEM_MASK_ROMANI) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_CIRCUS_LEADER) == ITEM_MASK_CIRCUS_LEADER) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_POSTMAN) == ITEM_MASK_POSTMAN) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_COUPLE) == ITEM_MASK_COUPLE) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_GREAT_FAIRY) == ITEM_MASK_GREAT_FAIRY) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_GIBDO) == ITEM_MASK_GIBDO) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_DON_GERO) == ITEM_MASK_DON_GERO) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_KAMARO) == ITEM_MASK_KAMARO) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_CAPTAIN) == ITEM_MASK_CAPTAIN) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_STONE) == ITEM_MASK_STONE) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_BREMEN) == ITEM_MASK_BREMEN) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_BLAST) == ITEM_MASK_BLAST) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_SCENTS) == ITEM_MASK_SCENTS) {
        count++;
    }
    if (func_001F3D5C(ITEM_MASK_GIANT) == ITEM_MASK_GIANT) {
        count++;
    }

    count -= func_80968E38(0);
    return count;
}
}
