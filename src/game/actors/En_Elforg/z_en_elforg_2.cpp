/* armcc 5.04 b82 matched TU. */
/* FUN_002d2058 (0x2D2058): as mm's EnElforg_TrappedByBubble: bobs above the bubble that holds it, and is free once the
 * bubble is gone. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

static inline s32 StepTo30Fps(s32 x) {
    return (x > 0) ? (s32)(x * 2.0f / 3.0f + 0.5f) : (s32)(x * 2.0f / 3.0f - 0.5f);
}

static inline void Math_Vec3f_CopyInline(Vec3f* dest, Vec3f* src) {
    CopyF32(&dest->x, &src->x);
    CopyF32(&dest->y, &src->y);
    CopyF32(&dest->z, &src->z);
}

void FUN_002d2058(EnElforg* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->actor.parent == NULL || self->actor.parent->update == NULL) {
        EnElforg_InitializeParams(self);
        self->actionFunc = EnElforg_FreeFloating;
    } else {
        self->actor.shape.yOffset += Math_SinS(StepTo30Fps(self->timer) << 9) * 10.0f;
        Math_Vec3f_CopyInline(&self->actor.world.pos, &self->actor.parent->world.pos);
        self->actor.world.pos.y += 12.0f;
    }
    play->actorCtx.flags |= ACTORCTX_FLAG_3;
}
}
