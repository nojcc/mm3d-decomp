/* armcc 5.04 b82 matched TU. */
/* FUN_00410288 (0x410288): starts the state its first byte asks for. Written from the game's code. */
#include "global.h"

typedef struct Unk410288 {
    /* 0x0 */ u8 next;
    /* 0x1 */ u8 changed;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ char unk_3[0x1];
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ char unk_5[0x3];
    /* 0x8 */ s16 unk_8;
    /* 0xA */ char unk_A[0x2];
    /* 0xC */ u8 unk_C;
} Unk410288;

extern "C" {

void FUN_00410288(Unk410288* self) {
    self->unk_C = self->unk_2;
    switch (self->next) {
        case 0:
            break;
        case 1:
            self->unk_8 = 0;
            if (self->unk_2 != 0) {
                self->unk_4 = 255;
                break;
            }
        case 2:
            self->unk_4 = 0;
            break;
    }
    self->changed = 0;
}
}
