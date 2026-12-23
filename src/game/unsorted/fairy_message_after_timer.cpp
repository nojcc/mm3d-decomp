/* armcc 5.04 b82 matched TU. */
/* FUN_00344eb8 (0x344EB8): once its timer runs out, has the player's fairy say a message chosen by its parameters.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Elf/z_en_elf.h"

typedef struct Unk344EB8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Actor* elfMsg;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ s32 timer;
} Unk344EB8;

extern "C" {

static s32 GetTextId(Unk344EB8* self) {
    if (self->actor.params & 0x8000) {
        return (self->actor.params & 0xFF) + 0x200;
    }
    return -((self->actor.params & 0xFF) + 0x200);
}

void FUN_00344eb8(Unk344EB8* self, PlayState* play) {
    Player* player;
    EnElf* tatl;

    if (self->timer != 0) {
        self->timer--;
        return;
    }
    player = GET_PLAYER(play);
    tatl = (EnElf*)player->tatlActor;
    player->tatlTextId = GetTextId(self);
    CutsceneManager_Queue(124, 0);
    tatl->elfMsg = self->elfMsg;
}
}
