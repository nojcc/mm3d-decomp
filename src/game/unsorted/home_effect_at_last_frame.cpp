/* armcc 5.04 b82 matched TU. */
/* FUN_0035930c (0x35930C): at its animation's last frame gives its reward and writes it in the notebook, once. Written
 * from the game's code. */
#include "global.h"

typedef void (*Unk35930CActionFunc)(struct Unk35930C* self, PlayState* play);

typedef struct Unk35930C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x1F4];
    /* 0x4D4 */ Unk35930CActionFunc actionFunc;
    /* 0x4D8 */ char unk_4D8[0xC];
    /* 0x4E4 */ u8 unk_4E4;
    /* 0x4E5 */ char unk_4E5[0x7C7];
    /* 0xCAC */ s16 animIndex;
    /* 0xCAE */ char unk_CAE[0x6A];
    /* 0xD18 */ s16 unk_D18;
} Unk35930C;

extern "C" {

void FUN_0035930c(Unk35930C* self, PlayState* play) {
    s16 curFrame = self->skelAnime.unk_3C.curFrame;

    s32 lastFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation) - 1;

    if (curFrame == lastFrame) {
        FUN_0049a2e8(play, 20.0f, &self->actor.home.pos);
        self->unk_D18 = 60;
        if (!(self->unk_4E4 & 0x80)) {
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x04));
            Message_BombersNotebookQueueEvent(play, 164, -1);
            Message_BombersNotebookQueueEvent(play, 165, -1);
            FUN_001d24e4(play);
        }
        Actor_PlaySfx(&self->actor, 0x1000519);
        self->unk_D18 = 0x4000;
        self->actionFunc = FUN_00266768;
    }
}
}
