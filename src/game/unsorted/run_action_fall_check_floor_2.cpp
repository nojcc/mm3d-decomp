/* armcc 5.04 b82. */
/* FUN_004d8834 (0x4D8834) and FUN_004d8914 (0x4D8914): as mm's EnEndingHero2_Update: each runs its action, falls
 * and checks the floor. Written from the game's code. */
#include "global.h"

struct Unk4D8834;

typedef void (*Unk4D8834ActionFunc)(struct Unk4D8834* self, PlayState* play);

typedef struct Unk4D8834 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70C];
    /* 0x904 */ Unk4D8834ActionFunc actionFunc;
} Unk4D8834;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_004d8834(Actor* thisx, PlayState* play) {
    Unk4D8834* self = (Unk4D8834*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f, 0x1D);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_004d8914(Actor* thisx, PlayState* play) {
    Unk4D8834* self = (Unk4D8834*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f, 0x1D);
}
#endif
}
