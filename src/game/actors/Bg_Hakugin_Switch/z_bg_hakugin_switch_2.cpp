/* armcc 5.04 b82 matched TU. */
/* FUN_004e835c (0x4E835C): draws the switch's model with its matrix, unless it is gone. Written from the game's code.
 */
#include "game/actors/Bg_Hakugin_Switch/z_bg_hakugin_switch.h"

extern "C" {

void FUN_004e835c(Actor* thisx, PlayState* play) {
    BgHakuginSwitch* self = (BgHakuginSwitch*)thisx;

    if (((thisx->params >> 5) & 1) && self->actionFunc == func_80B16520) {
        return;
    }
    FUN_001fe898(self->model, &thisx->modelMtx);
    FUN_0020a898(self->model, 0);
}
}
