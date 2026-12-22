/* armcc 5.04 b82 matched TU. */
/* FUN_003e8170 (0x3E8170): stops the weather once the player is out of the actor's range. Written from the game's code.
 */
#include "global.h"

typedef void (*Unk3E8170Func)(Unk3E8170* self, PlayState* play);

struct Unk3E8170 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk3E8170Func actionFunc;
}; // size = 0x1FC

#define RANGE100(thisx) ((u8)(((thisx)->params >> 8) & 0xFF) * 100.0f)

extern "C" {

void FUN_003e8170(Unk3E8170* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    if (Actor_WorldDistXZToActor(&player->actor, &self->actor) > RANGE100(&self->actor) + 10.0f) {
        FUN_0017e63c(CURRENT_DAY == 3 ? 6 : 0);
        self->actionFunc = FUN_002fca7c;
    }
}
}
