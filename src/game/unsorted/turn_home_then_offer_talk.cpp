/* armcc 5.04 b82 matched TU. */
/* FUN_00418014 (0x418014): turns to its home angle and offers to talk. Written from the game's code. */
#include "global.h"

struct Unk418014 { /* 0x000 */
    Actor actor;
    char p0[0x200 - 0x1F8];
    SkelAnime skelAnime;
    char p[0xC60 - 0x200 - sizeof(SkelAnime)];
    u16 flags;
    char q[2];
    void (*actionFunc)(Actor*, PlayState*);
};

extern "C" {

void FUN_00418014(Unk418014* self, PlayState* play) {
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    SkelAnime_Update(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        FUN_0050f550(&self->skelAnime, (AnimationHeader*)20);
        self->actionFunc = FUN_00417ebc;
        self->flags &= ~4;
    } else if (self->actor.xzDistToPlayer < 100.0f) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
