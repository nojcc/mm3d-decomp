/* armcc 5.04 b82 matched TU. */
/* FUN_00239320 (0x239320): a joint's matrix in a model's skeleton (Model, include/z3Dactor.h); the player's draw reads
 * joint 17 through it. FUN_0021aa04 and FUN_0021aa14 show and hide a joint through the model's unk_A0
 * (include/grezzo/class_0063bce4.h), and FUN_005ec12c passes a byte to its slot 16. FUN_0020bb00 (0x20BB00) asks
 * its slot 7 whether the joint is shown. Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/anim_player_factories.h"
#include "grezzo/class_0063bce4.h"

extern "C" {

MtxF* FUN_00239320(Model* model, s32 jointIndex) {
    return &model->skeleton->jointMtxs[jointIndex];
}

void FUN_0021aa04(Model* model, s32 jointIndex) {
    model->unk_A0->FUN_005e95b8(jointIndex);
}

void FUN_0021aa14(Model* model, s32 jointIndex) {
    model->unk_A0->FUN_005e9c60(jointIndex);
}

void FUN_005ec12c(Model* model, u8 arg) {
    model->unk_A0->vfunc_40(arg);
}

s8 FUN_0020bb00(Model* model, s32 jointIndex) {
    return model->unk_A0->FUN_00610860(jointIndex);
}
}
