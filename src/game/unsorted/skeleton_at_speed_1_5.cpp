/* armcc 5.04 b82. FUN_00328f54 is NON_MATCHING: see the comment on it. */
/* FUN_00328f54 (0x328F54): sets up its skeleton, hides a part of its model and starts FUN_00268d40. Written from the
 * game's code. */
#include "global.h"

struct Unk328F54;
typedef void (*Unk328F54ActionFunc)(struct Unk328F54* self, PlayState* play);

typedef struct Unk328F54 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ Unk328F54ActionFunc actionFunc;
} Unk328F54;

extern "C" {

#ifdef NON_MATCHING
// 4 words off. It matches with the speed set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_00328f54(Unk328F54* self, PlayState* play) {
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 3, 0, 0, 0);
    self->skelAnime.unk_3C.playSpeed = 1.5f;
    self->skelAnime.unk_89 = 1;
    FUN_0021aa14(self->skelAnime.model, 2);
    self->actor.flags &= ~1;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, D_006828BC, 0);
    self->skelAnime.unk_89 = 0;
    self->actionFunc = (Unk328F54ActionFunc)FUN_00268d40;
}
#endif
}
