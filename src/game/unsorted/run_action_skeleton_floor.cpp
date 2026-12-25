/* armcc 5.04 b82. */
/* FUN_0034f2e4 (0x34F2E4): runs its action, updates the skeleton and checks the floor. The profile that holds it
 * (id 0x1F1) is not named yet. Written from the game's code. */
#include "global.h"

struct Unk34F2E4;

typedef void (*Unk34F2E4ActionFunc)(struct Unk34F2E4* self, PlayState* play);

typedef struct Unk34F2E4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA90];
    /* 0xD14 */ Unk34F2E4ActionFunc actionFunc;
} Unk34F2E4;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_0034f2e4(Actor* thisx, PlayState* play) {
    Unk34F2E4* self = (Unk34F2E4*)thisx;

    self->actionFunc(self, play);
    SkelAnime_Update(&self->skelAnime);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 12.0f, 0.0f, 4);
}
#endif
}
