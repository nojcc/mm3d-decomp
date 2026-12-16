/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c.
 * EnElfgrp_GetHeldFairiesCount, in its own unit, with EnElfgrp_GetFountainFairiesCount static here: MM3D inlines it.
 * Function bodies unchanged, with MM3D's stray fairy counts (STRAY_FAIRY_TOTAL 20). */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

extern "C" {

// Number of Stray Fairies in currently in Fountain
static s32 EnElfgrp_GetFountainFairiesCount(PlayState* play, s32 type) {
    s32 numberInFountain;

    if ((type < ENELFGRP_TYPE_MAGIC) || (type > ENELFGRP_TYPE_KINDNESS)) {
        return 0;
    }

    if (type == ENELFGRP_TYPE_MAGIC) {
        if (gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 & 1) {
            return STRAY_FAIRY_TOTAL;
        } else {
            return STRAY_FAIRY_TOTAL - 1;
        }
    }

    numberInFountain = (gCommonData.save.permanentSceneFlags[play->sceneNum].unk_14 >> (((type - 1) * 5) + 1)) & 0x1F;
    if (numberInFountain < STRAY_FAIRY_TOTAL - STRAY_FAIRY_SCATTERED_TOTAL) {
        numberInFountain = STRAY_FAIRY_TOTAL - STRAY_FAIRY_SCATTERED_TOTAL;
    } else if (numberInFountain > STRAY_FAIRY_TOTAL) {
        numberInFountain = STRAY_FAIRY_TOTAL;
    }
    return numberInFountain;
}

s32 EnElfgrp_GetHeldFairiesCount(PlayState* play, s32 type) {
    if ((type <= ENELFGRP_TYPE_MAGIC) || (type > ENELFGRP_TYPE_KINDNESS)) {
        return 0;
    }

    // Number in fountain originally + total number collected - number currently in fountain
    return (STRAY_FAIRY_TOTAL - STRAY_FAIRY_SCATTERED_TOTAL) + gCommonData.save.strayFairies[type - 1] -
           EnElfgrp_GetFountainFairiesCount(play, type);
}
}
