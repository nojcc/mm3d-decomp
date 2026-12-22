/* armcc 5.04 b82 matched TU. */
/* FUN_0040a4b8 (0x40A4B8): steps the timer at +0x250 down to 0 and runs the actor's action function at +0x1F8.
 * FUN_0047cab8 (0x47CAB8): steps the timer at +0x204 down to 0 and runs the actor's action function at +0x1F8.
 * Written from the game's code. */
#include "global.h"

struct Unk40A4B8;
typedef void (*Unk40A4B8ActionFunc)(struct Unk40A4B8*, PlayState*);

typedef struct Unk40A4B8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk40A4B8ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x54];
    /* 0x250 */ s16 unk_250;
} Unk40A4B8;

struct Unk47CAB8;
typedef void (*Unk47CAB8ActionFunc)(struct Unk47CAB8*, PlayState*);

typedef struct Unk47CAB8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk47CAB8ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x8];
    /* 0x204 */ s16 unk_204;
} Unk47CAB8;

extern "C" {

void FUN_0040a4b8(Unk40A4B8* self, PlayState* play) {
    s16 timer = self->unk_250;

    if (timer > 0) {
        self->unk_250 = timer - 1;
    }
    self->actionFunc(self, play);
}

void FUN_0047cab8(Unk47CAB8* self, PlayState* play) {
    s16 timer = self->unk_204;

    if (timer != 0) {
        self->unk_204 = timer - 1;
    }
    self->actionFunc(self, play);
}
}
