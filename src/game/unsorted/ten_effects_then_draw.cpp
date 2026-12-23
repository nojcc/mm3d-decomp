/* armcc 5.04 b82 matched TU. */
/* FUN_00501f54 (0x501F54): acts, runs its ten effects and draws while any is left. Written from the game's code. */
#include "global.h"

struct Unk501F54Effect {
    s8 kind;
    s8 timer;
    char p[0xE];
};
struct Unk501F54 { /* 0x000 */
    Actor actor;
    char p[0xEFC - 0x1F8];
    void (*actionFunc)(Unk501F54*, PlayState*);
};
static inline s32 UpdateEffects(PlayState* play) {
    s32 any = false;
    s32 i;
    Unk501F54Effect* effect = (Unk501F54Effect*)((char*)play + 0x10F24);

    for (i = 0; i < 10; i++, effect++) {
        if (effect->timer > 0) {
            D_00679F64[effect->kind](effect);
            effect->timer--;
            any = true;
        }
    }
    return any;
}

extern "C" {

void FUN_00501f54(Actor* thisx, PlayState* play2) {
    Unk501F54* self = (Unk501F54*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    if (UpdateEffects(play)) {
        self->actor.draw = FUN_00501df4;
    } else {
        self->actor.draw = NULL;
    }
}
}
