/* armcc 5.04 b82 matched TU. */
/* FUN_004f7a14 (0x4F7A14): in a room of the type 5, unless its byte at +0x1FF is 4, sets the registers 0x22A to 0x22E
 * and plays a sound. Written from the game's code. */
#include "global.h"

typedef struct Unk4F7A14 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7];
    /* 0x1FF */ u8 unk_1FF;
} Unk4F7A14;

extern "C" {

void FUN_004f7a14(PlayState* play, Unk4F7A14* self) {
    if (self->unk_1FF != 4 && play->roomType == 5) {
        gRegEditor->data[0x220] = 45;
        gRegEditor->data[0x221] = 255;
        gRegEditor->data[0x222] = 255;
        gRegEditor->data[0x223] = 255;
        gRegEditor->data[0x224] = 0;
        Audio_PlaySfx(0x10007A0);
    }
}
}
