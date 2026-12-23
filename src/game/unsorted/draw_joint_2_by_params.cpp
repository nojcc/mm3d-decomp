/* armcc 5.04 b82 matched TU. */
/* FUN_0035df54 (0x35DF54): shows or hides the joint 2 by its parameter and draws the skeleton. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk35DF54 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
} Unk35DF54;

extern "C" {

void FUN_0035df54(Actor* thisx, PlayState* play) {
    Unk35DF54* self = (Unk35DF54*)thisx;
    Model* model = self->skelAnime.model;

    FUN_0021aa04(model, 2);
    if ((u16)thisx->params == 1) {
        FUN_0021aa14(model, 2);
    }
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_002efdb8, FUN_002bc70c, thisx, 0);
}
}
