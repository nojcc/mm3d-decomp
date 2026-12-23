/* armcc 5.04 b82 matched TU. */
/* ObjMoonStone_Draw (0x4CEF9C): draws its three models, the last one facing the camera. Written from the game's code.
 */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

void ObjMoonStone_Draw(Actor* thisx, PlayState* play) {
    ObjMoonStone* self = (ObjMoonStone*)thisx;

    Mtx34 mtx(thisx->modelMtx);

    if (self->model1 != NULL) {
        FUN_001fe898(self->model1, &mtx);
        FUN_0020a898(self->model1, 0);
    }
    if (self->model3 != NULL) {
        FUN_001fe898(self->model3, &mtx);
        FUN_0020a898(self->model3, 0);
    }
    FUN_0022cd1c(&mtx, &play->billboardMtxF);
    if (self->model2 != NULL) {
        FUN_001fe898(self->model2, &mtx);
        FUN_0020a898(self->model2, 0);
    }
}
}
