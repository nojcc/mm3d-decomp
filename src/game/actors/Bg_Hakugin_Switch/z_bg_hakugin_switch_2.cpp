/* armcc 5.04 b82 matched TU. */
/* FUN_004e835c (0x4E835C): draws the switch's model with its matrix, unless it is gone. Written from the game's code.
 */
#include "game/actors/Bg_Hakugin_Switch/z_bg_hakugin_switch.h"

typedef struct Unk4E835C {
    /* 0x000 */ BgHakuginSwitch base;
    /* 0x27C */ char unk_27C[0x8];
    /* 0x284 */ void* model;
} Unk4E835C;

extern "C" {

void FUN_004e835c(Actor* thisx, PlayState* play) {
    Unk4E835C* self = (Unk4E835C*)thisx;

    if (((thisx->params >> 5) & 1) && self->base.actionFunc == func_80B16520) {
        return;
    }
    FUN_001fe898(self->model, &thisx->modelMtx);
    FUN_0020a898(self->model, 0);
}
}
