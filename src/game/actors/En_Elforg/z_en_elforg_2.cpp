/* armcc 5.04 b82. FUN_002d2058 is NON_MATCHING: see the comment on it. */
/* FUN_002d2058 (0x2D2058): as mm's EnElforg_TrappedByBubble: bobs above the bubble that holds it, and is free once the
 * bubble is gone. Written from the game's code. */
#include "global.h"
#include "copy_vec3f.h"
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

#ifdef NON_MATCHING
// 5 words off. It matches with the timer scaled in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_002d2058(EnElforg* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->actor.parent == NULL || self->actor.parent->update == NULL) {
        EnElforg_InitializeParams(self);
        self->actionFunc = EnElforg_FreeFloating;
    } else {
        s32 timer =
            (self->timer > 0) ? (s32)(self->timer * 2.0f / 3.0f + 0.5f) : (s32)(self->timer * 2.0f / 3.0f - 0.5f);

        self->actor.shape.yOffset += Math_SinS(timer << 9) * 10.0f;
        CopyVec3f(&self->actor.world.pos, &self->actor.parent->world.pos);
        self->actor.world.pos.y += 12.0f;
    }
    play->actorCtx.flags |= ACTORCTX_FLAG_3;
}
#endif
}
