/* armcc 5.04 b82 matched TU. */
/* FUN_0043fb78 (0x43FB78): starts its cutscene and wakes the owl statue once the player stands before it. Written from
 * the game's code. */
#include "global.h"

typedef void (*Unk43FB78ActionFunc)(struct Unk43FB78* self, PlayState* play);

typedef struct Unk43FB78 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70];
    /* 0x268 */ Unk43FB78ActionFunc actionFunc;
    /* 0x26C */ char unk_26C[0xC];
    /* 0x278 */ s16 csId;
} Unk43FB78;

extern "C" {

s32 FUN_0043fb78(Unk43FB78* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player != NULL && player->actor.world.pos.y == self->actor.world.pos.y &&
        player->actor.world.pos.x >= self->actor.world.pos.x - 180.0f &&
        player->actor.world.pos.x <= self->actor.world.pos.x + 180.0f &&
        player->actor.world.pos.z >= self->actor.world.pos.z &&
        player->actor.world.pos.z <= self->actor.world.pos.z + 500.0f) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
            SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(131, 0x10));
            Sram_ActivateOwl(self->actor.params & 0xF);
            self->actionFunc = FUN_0043f834;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    return true;
}
}
