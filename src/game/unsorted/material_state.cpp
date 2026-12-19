/* armcc 5.04 b82 matched TU. */
/* A small setter on an object with a translucency flag at +6 (0x5E7CDC sets it from a colour's alpha, 0x1B6518
 * sets it directly, both marking +0x4FA dirty when it changes). No assert string names the file and no zeldaret
 * counterpart, so the names are placeholders. */
#include "global.h"

extern "C" {

typedef struct MaterialState {
    /* 0x0 */ char unk_0[0x6];
    /* 0x6 */ s8 translucent;
    /* 0x7 */ u8 unk_7;
} MaterialState;

void FUN_00603c40(MaterialState* self) {
    if (self->translucent) {
        self->unk_7 = 1;
    }
}
}
