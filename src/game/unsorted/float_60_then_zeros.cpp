/* armcc 5.04 b82 matched TU. */
/* FUN_00161d28 (0x161D28): sets the float at +4 to 60 and clears the four words after it. Written from the game's code.
 */
#include "global.h"

typedef struct Unk161D28 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} Unk161D28;

extern "C" {

void FUN_00161d28(Unk161D28* self) {
    self->unk_04 = 60.0f;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
}
}
