/* armcc 5.04 b82 matched TU. */
/* FUN_00337258 (0x337258): draws a random timer and three small random speeds and starts FUN_002511d8. It is an
 * actor's action function (0x4B9248 sets it). Written from the game's code. */
#include "global.h"

struct Unk337258;

typedef void (*Unk337258ActionFunc)(struct Unk337258*, PlayState*);

typedef struct Unk337258 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk337258ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x8];
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ Vec3f unk_208;
    /* 0x214 */ char unk_214[0x8];
    /* 0x21C */ s16 unk_21C;
} Unk337258;

extern "C" {

void FUN_002511d8(Unk337258* self, PlayState* play); // 0x2511D8, not read yet
void FUN_00337258(Unk337258* self, PlayState* play) {
    self->unk_204 = 0.02f;
    self->unk_21C = FUN_001f7488(12, 24);
    self->unk_208.x = Rand_CenteredFloat(1.0f) * 0.007f;
    self->unk_208.y = Rand_CenteredFloat(1.0f) * 0.005f;
    self->unk_208.z = Rand_CenteredFloat(1.0f) * 0.007f;
    self->actionFunc = FUN_002511d8;
}
}
