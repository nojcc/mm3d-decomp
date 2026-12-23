/* armcc 5.04 b82 matched TU. */
/* FUN_004e16c0 (0x4E16C0): runs its action, and changes the light when the player is in an area. Written from the
 * game's code. */
#include "global.h"

struct Unk4E16C0;
typedef void (*Unk4E16C0ActionFunc)(struct Unk4E16C0* self, PlayState* play);

typedef struct Unk4E16C0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1C];
    /* 0x214 */ Unk4E16C0ActionFunc actionFunc;
} Unk4E16C0;

extern "C" {

static inline void UpdateLight(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->actor.prevPos.y >= 2500.0f && player->actor.world.pos.y < 2500.0f) {
        play->lightBlend = 1.0f;
        Environment_ChangeLightSetting(play, 0);
    }
}

void FUN_004e16c0(Unk4E16C0* self, PlayState* play) {
    self->actionFunc(self, play);
    UpdateLight(play);
}
}
