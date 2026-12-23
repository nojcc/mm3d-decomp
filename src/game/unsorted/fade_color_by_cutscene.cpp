/* armcc 5.04 b82 matched TU. */
/* FUN_00404c6c (0x404C6C): runs its action and sets the color it draws with, light or black. Written from the game's
 * code. */
#include "global.h"

struct Unk404C6C;
typedef void (*Unk404C6CActionFunc)(struct Unk404C6C* self, PlayState* play);

typedef struct Unk404C6C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk404C6CActionFunc actionFunc;
} Unk404C6C;

extern "C" {

void FUN_00404c6c(Unk404C6C* self, PlayState* play) {
    self->actionFunc(self, play);
    Color_RGBAf color;

    if (play->soaringCsOrSoTCsPlaying) {
        color.r = 0.96470588f;
        color.g = 0.96470588f;
        color.b = 0.9254902f;
        color.a = 1.0f;
    } else {
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 1.0f;
    }
    FUN_005e6aec(FUN_00124cc8(), &color);
}
}
