/* armcc 5.04 b82 matched TU. */
/* FUN_001b5788 (0x1B5788): stops it when it is running and its voice is not in the states 1 or 2: calls its callback
 * with 0 and clears its flags. Written from the game's code. */
#include "global.h"

typedef struct Unk1B5788Voice {
    /* 0x00 */ char unk_00[0x11];
    /* 0x11 */ u8 state;
} Unk1B5788Voice;

typedef struct Unk1B5788 {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ void (*callback)(struct Unk1B5788* self, s32 arg, void* data);
    /* 0x10 */ void* data;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ Unk1B5788Voice* voice;
} Unk1B5788;

extern "C" {

void FUN_001b5788(Unk1B5788* self) {
    if (self->unk_14 == 0 || self->unk_16 == 0 || self->unk_00 == NULL || self->voice == NULL) {
        return;
    }
    if (self->voice->state == 1 || self->voice->state == 2) {
        return;
    }
    if (self->callback != NULL) {
        self->callback(self, 0, self->data);
    }
    self->unk_16 = 0;
    self->unk_15 = 0;
}
}
