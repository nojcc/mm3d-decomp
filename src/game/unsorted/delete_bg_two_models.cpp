/* armcc 5.04 b82 matched TU. */
/* FUN_003d51e0 (0x3D51E0): deletes the BgActor whose id is at +0x1F8 and frees the models at +0x214 and +0x218. Written
 * from the game's code. */
#include "global.h"
#include "game/actors/En_Sekihi/z_en_sekihi.h"

extern "C" {

void FUN_003d51e0(EnSekihi* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
}
}
