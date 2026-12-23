/* armcc 5.04 b82 matched TU. */
/* FUN_002c8578 (0x2C8578): as mm's func_80A289C8: shrinks, and once it is half its size changes to its other form.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void FUN_002c8578(EnBigpamet* self, PlayState* play) {
    self->unk_CD8 -= 0.1f;
    if (self->unk_CD8 < 0.5f) {
        self->actor.draw = (ActorFunc)FUN_00478754;
        FUN_00515538(&self->snapperSkelAnime, (struct AnimationHeader*)9, -3.0f);
        self->unk_CD8 = 0.1f;
        self->unk_CD4 = 1.0f;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actionFunc = func_80A28A98;
    }
    func_80A27DD8(self, play);
}
}
