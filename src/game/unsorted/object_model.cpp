/* armcc 5.04 b82 matched TU. */
/* FUN_00231cb0 (0x231CB0), MM3D's: makes a model (Model, include/z3Dactor.h) of one CMB in a loaded object's archive,
 * through the maker FUN_001f19e8 returns, and gives its material animation the archive's CMAB cmabIndex unless that is
 * negative. EffectSsEnIce_Init calls it. An object that is not loaded gives the archive of a NULL entry, as
 * Actor_GetObjectZARInfo does. Written from the game's code: no zeldaret counterpart. No assert string names the
 * file, so the name is a placeholder. */
#include "global.h"

extern "C" {

Model* FUN_00231cb0(PlayState* play, void* arg1, s32 objectId, s32 cmbIndex, s32 cmabIndex) {
    ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, objectId))->zarInfo;
    Model* model = (Model*)FUN_001fd6f4(FUN_001f19e8(), ZARInfo_GetCMBByIndex(zarInfo, cmbIndex, 1), arg1);

    if (cmabIndex >= 0) {
        model->materialAnim->SetAnim(FUN_001f269c(zarInfo, cmabIndex));
    }
    return model;
}
}
