/* armcc 5.04 b82 matched TU. */
/* FUN_00466bac (0x466BAC): draws its model, at the wall's height while func_80BA2AB4 runs. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Obj_Nozoki/z_obj_nozoki.h"

extern "C" {

void FUN_00466bac(Actor* thisx, PlayState* play) {
    ObjNozoki* self = (ObjNozoki*)thisx;

    if (self->model == NULL) {
        return;
    }
    if (self->unk_15C == 0 && self->actionFunc == func_80BA2AB4) {
        Mtx34 mtx(thisx->modelMtx);

        CopyF32(&mtx.mf[1][3], &self->wallPosY);
        FUN_0041245c(play, self->model, &mtx);
    } else {
        FUN_0041245c(play, self->model, &thisx->modelMtx);
    }
}
}
