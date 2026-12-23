/* armcc 5.04 b82 matched TU. */
/* FUN_003b7a80 (0x3B7A80): updates both skeletons, and once its message is advanced ends its cutscene and starts
 * FUN_00446650. Written from the game's code. */
#include "global.h"

typedef void (*Unk3B7A80ActionFunc)(struct Unk3B7A80* self, PlayState* play);

typedef struct Unk3B7A80 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x6E8];
    /* 0x974 */ SkelAnime skelAnime2;
    /* 0xA00 */ char unk_A00[0x260];
    /* 0xC60 */ u16 flags;
    /* 0xC64 */ Unk3B7A80ActionFunc actionFunc;
} Unk3B7A80;

extern "C" {

void FUN_003b7a80(Actor* thisx, PlayState* play) {
    Unk3B7A80* self = (Unk3B7A80*)thisx;

    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->skelAnime2);
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT && Message_ShouldAdvance(play)) {
        if (self->flags & 0x800) {
            self->flags &= ~0x800;
            CutsceneManager_Stop(thisx->csId);
        }
        Message_CloseTextbox(play);
        self->actionFunc = FUN_00446650;
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
        CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(83, 0x08));
    }
}
}
