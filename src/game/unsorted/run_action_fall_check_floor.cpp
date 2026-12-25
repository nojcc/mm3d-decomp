/* armcc 5.04 b82. */
/* FUN_004d88a4 (0x4D88A4): as mm's EnEndingHero2_Update: runs its action, falls and checks the floor. FUN_004d89b4
 * (0x4D89B4): as mm's EnEndingHero2_Update: runs its action, falls and checks the floor. FUN_004dbb98 (0x4DBB98):
 * runs its action, falls and checks the floor, in one scene and room with one more flag. Written from the game's
 * code. */
#include "global.h"

struct Unk4D88A4;
typedef void (*Unk4D88A4ActionFunc)(struct Unk4D88A4* self, PlayState* play);

typedef struct Unk4D88A4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x914];
    /* 0xB0C */ Unk4D88A4ActionFunc actionFunc;
} Unk4D88A4;

struct Unk4D89B4;
typedef void (*Unk4D89B4ActionFunc)(struct Unk4D89B4* self, PlayState* play);

typedef struct Unk4D89B4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8AC];
    /* 0xAA4 */ Unk4D89B4ActionFunc actionFunc;
} Unk4D89B4;

struct Unk4DBB98;
typedef void (*Unk4DBB98ActionFunc)(struct Unk4DBB98* self, PlayState* play);

typedef struct Unk4DBB98 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ Unk4DBB98ActionFunc actionFunc;
} Unk4DBB98;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_004d88a4(Actor* thisx, PlayState* play) {
    Unk4D88A4* self = (Unk4D88A4*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f, 0x1D);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_004d89b4(Actor* thisx, PlayState* play) {
    Unk4D89B4* self = (Unk4D89B4*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f, 0x1D);
}
#endif

#ifdef NON_MATCHING
// 7 words off: self and play are in each other's registers (r4 and r5).
void FUN_004dbb98(Actor* thisx, PlayState* play) {
    Unk4DBB98* self = (Unk4DBB98*)thisx;
    s32 flags;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    flags = 5;
    if (play->sceneNum == 0x61 && play->roomNum == 4) {
        flags |= 0x800;
    }
    Actor_UpdateBgCheckInfo(play, &self->actor, 12.0f, 4.0f, 0.0f, flags);
}
#endif
}
