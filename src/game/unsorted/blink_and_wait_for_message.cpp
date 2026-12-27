/* armcc 5.04 b82 matched TU. */
/* FUN_002e7fa8 (0x2E7FA8): blinks and waits for its message. Written from the game's code. */
#include "global.h"

struct Unk2E7FA8;

typedef void (*Unk2E7FA8ActionFunc)(Unk2E7FA8* self, PlayState* play);

struct Unk2E7FA8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC0];
    /* 0x348 */ Unk2E7FA8ActionFunc actionFunc;
    /* 0x34C */ char unk_34C[0xC8A];
    /* 0xFD6 */ u16 state;
    /* 0xFD8 */ char unk_FD8[0x7];
    /* 0xFDF */ u8 blinkTimer;
};

// The game has a copy of this: Actor_ChangeAnimationByInfo (0x388C04).
static inline void ChangeAnimationByInfoInline(SkelAnime* skelAnime, struct AnimationInfo* info, s32 index) {
    Actor_ChangeAnimationByInfo2(skelAnime, info, index);
    skelAnime->unk_89 = ((s32)info[0].animation == 0 || (s32)info[0].animation == 16);
}

extern "C" {

void FUN_002e7fa8(Unk2E7FA8* self, PlayState* play) {
    if (self->blinkTimer != 0) {
        self->blinkTimer--;
    }
    switch (Message_GetState(&play->msgCtx)) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            if (play->gameplayFrames % 3 == 0) {
                self->blinkTimer = 2;
            }
            break;
        case 5:
            if (Message_ShouldAdvance(play)) {
                Message_StartTextbox(play, 0x13F7, &self->actor);
                if (self->state == 2) {
                    ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 11);
                }
            }
            break;
        case 6:
            if (Message_ShouldAdvance(play)) {
                self->actionFunc = (Unk2E7FA8ActionFunc)FUN_0045e824;
            }
            break;
    }
}
}
