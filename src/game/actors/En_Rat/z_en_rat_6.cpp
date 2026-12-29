/* armcc 5.04 b82 NON_MATCHING. */
/* EnRat_Draw (0x3A525C): draws the rat. While the telescope is in use it sets up the materials of its two models
 * (0x3A52D0); otherwise the rat is see-through while FUN_003e2dc8's ratio is below 1. Written from the game's code;
 * mm's only draws the skeleton. */
#include "game/actors/En_Rat/z_en_rat.h"

extern "C" {

#ifdef NON_MATCHING
// About 17 words off.
void EnRat_Draw(Actor* thisx, PlayState* play) {
    EnRat* self = (EnRat*)thisx;

    if (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON) {
        FUN_0059c0d4(GET_PLAYER(play), FUN_001f26c8(self->skelAnime.model), &self->actor.world.pos, 0.0f);
        FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
        ModelMaterial_SetUnk4F2(FUN_001f26c8(self->skelAnime.model), false);
        FUN_001b6518(FUN_001f26c8(self->skelAnime.model), 1);
        FUN_005e7c70(FUN_001f26c8(self->skelAnime.model), 4, 1.0f);
        FUN_001b654c(FUN_001f26c8(self->skelAnime.model), 1);
        FUN_00200db4(play, &self->actor, FUN_001f26c8(self->skelAnime.model));
        FUN_001feb28(play, &self->actor, FUN_001f26c8(self->skelAnime.model));

        FUN_001e4d54(FUN_001f26c8(self->unk_62C), 4);
        ModelMaterial_SetUnk4F2(FUN_001f26c8(self->unk_62C), false);
        FUN_001b6518(FUN_001f26c8(self->unk_62C), 1);
        FUN_005e7c70(FUN_001f26c8(self->unk_62C), 4, 1.0f);
        FUN_001b654c(FUN_001f26c8(self->unk_62C), 1);
        FUN_00200db4(play, &self->actor, FUN_001f26c8(self->unk_62C));
        FUN_001feb28(play, &self->actor, FUN_001f26c8(self->unk_62C));

        FUN_001b6538((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
        FUN_001b654c((ModelMaterial*)self->actor.unk_17C, 0);
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002af2cc, FUN_002af310, &self->actor, 1);
    } else {
        FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);

        f32 alpha = FUN_003e2dc8(&self->actor);

        if (alpha < 1.0f) {
            FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
            ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, false);
            FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 1);
            FUN_005e7c70((ModelMaterial*)self->actor.unk_17C, 4, alpha);
        } else {
            FUN_001b6538((ModelMaterial*)self->actor.unk_17C, 4);
            FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
        }
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002af2cc, FUN_002af310, &self->actor, 0);
    }
}
#endif
}
