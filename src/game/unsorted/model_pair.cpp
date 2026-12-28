/* armcc 5.04 b82 matched TU. */
/* FUN_005efbf8 (0x5EFBF8) makes a model of CMB cmbIndex in gameplay_keep's archive into a model and its CMB manager
 * (twelve actor calls, among them 0x2DB4D8), passes 2 to FUN_005ec12c, and plays CMAB cmabIndex on its material
 * animation, looped at speed 1. FUN_005efcec (0x5EFCEC) frees the model (the actor at 0x2DB5F0 and FireObj_Destroy call
 * it) through FUN_001ee4b4, then clears both words. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

typedef struct ModelPair {
    /* 0x00 */ Model* model;
    /* 0x04 */ void* cmb; // the CMB manager the model was made of
} ModelPair;

void FUN_005efbf8(ModelPair* pair, PlayState* play, void* arg2, s32 cmbIndex, s32 cmabIndex) {
    ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;
    AnimPlayer* anim;

    pair->cmb = ZARInfo_GetCMBByIndex(zarInfo, cmbIndex, 1);
    pair->model = (Model*)FUN_001fd6f4(FUN_001f19e8(), pair->cmb, arg2);
    FUN_005ec12c(pair->model, 2);
    anim = pair->model->materialAnim;
    anim->SetAnim(FUN_001f269c(zarInfo, cmabIndex));
    anim->SetLoop(true);
    anim->SetSpeed(1.0f);
}

void FUN_005efcec(ModelPair* pair) {
    if (pair->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), pair->model);
        pair->model = NULL;
    }
    pair->cmb = NULL;
}
}
