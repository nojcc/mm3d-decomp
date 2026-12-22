/* armcc 5.04 b82 matched TU. */
/* FUN_0046c0dc (0x46C0DC): when the timer at +0x226 is 0, stops the cutscene at +0x224 and sets the action to
 * func_80BC4530; then counts the timer down. Written from the game's code. */
#include "global.h"

typedef struct Unk46C0DC {
    /* 0x000 */ char unk_000[0x220];
    /* 0x220 */ void (*actionFunc)(struct Unk46C0DC* self, PlayState* play);
    /* 0x224 */ s16 csId;
    /* 0x226 */ u16 timer;
} Unk46C0DC;

extern "C" {

void func_80BC4530(Unk46C0DC* self, PlayState* play); // 0x2AC50C

void FUN_0046c0dc(Unk46C0DC* self) {
    if (self->timer == 0) {
        CutsceneManager_Stop(self->csId);
        self->actionFunc = func_80BC4530;
    }
    self->timer--;
}
}
