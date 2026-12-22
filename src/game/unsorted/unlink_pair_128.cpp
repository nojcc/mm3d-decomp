/* armcc 5.04 b82 matched TU. */
/* FUN_00377150 (0x377150): clears the links between its object and the objects at +0x128 and +0x12C, which point back
 * at it. Written from the game's code. */
#include "global.h"

typedef struct Unk377150 {
    /* 0x000 */ char unk_000[0x128];
    /* 0x128 */ struct Unk377150* unk_128;
    /* 0x12C */ struct Unk377150* unk_12C;
} Unk377150;

extern "C" {

void FUN_00377150(Unk377150* self) {
    if (self->unk_128 != NULL) {
        self->unk_128->unk_12C = NULL;
    }
    if (self->unk_12C != NULL) {
        self->unk_12C->unk_128 = NULL;
    }
}
}
