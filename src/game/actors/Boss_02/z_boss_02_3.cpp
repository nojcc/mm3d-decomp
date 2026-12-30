/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_02/z_boss_02.c.
 * FUN_0026ea9c (0x26EA9C) turns the camera to one of the two Twinmolds: the lines of mm's func_809DEAC4 for its states
 * 101 to 103 that are about subCamAt. `this` is `self`, and `twinmold` is mm's sp68, chosen by unk_244 (mm's
 * unk_0194). MM3D has them in a function of their own, which that function's counterpart (0x263244) calls at 0x264D44,
 * and keeps mm's sRedTwinmold, sBlueTwinmold and sGiantModeScaleFactor in PlayState. CopyVec3f copies each of the two
 * vectors where the game's bytes copy it through core registers (0x26EAF0 to 0x26EB0C, 0x26EBA8 to 0x26EBBC;
 * CONTRIBUTING section 6). No assert string names the file. */
#include "game/actors/Boss_02/z_boss_02.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_0026ea9c(Boss02* self, PlayState* play) {
    Boss02* twinmold;

    if (self->unk_244 == 0) {
        twinmold = play->sRedTwinmold;
    } else {
        twinmold = play->sBlueTwinmold;
    }

    if ((self->unk_67A0 == 101) || (self->unk_67A0 == 103)) {
        CopyVec3f(&self->subCamAtNext, &twinmold->actor.world.pos);
    } else {
        CopyVec3f(&self->subCamAtNext, &twinmold->unk_5D7C[twinmold->unk_5E2C]);
    }

    if (self->subCamAtNext.y < (100.0f * play->sGiantModeScaleFactor)) {
        self->subCamAtNext.y = (100.0f * play->sGiantModeScaleFactor);
    }

    Math_ApproachF(&self->subCamAt.x, self->subCamAtNext.x, 0.3f, self->subCamAtVel * 500.0f);
    Math_ApproachF(&self->subCamAt.y, self->subCamAtNext.y, 0.3f, self->subCamAtVel * 500.0f);
    Math_ApproachF(&self->subCamAt.z, self->subCamAtNext.z, 0.3f, self->subCamAtVel * 500.0f);
    Math_ApproachF(&self->subCamAtVel, 1.0f, 1.0f, 0.02f);
}
}
