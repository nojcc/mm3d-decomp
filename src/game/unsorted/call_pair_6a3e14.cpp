/* armcc 5.04 b82 matched TU. */
/* FUN_00108a54 (0x108A54): calls the functions at +0x40 and +0x44 of D_006A3E14, when they are set, with the words at
 * +0x80 and +0x84. Written from the game's code. */
#include "global.h"

typedef struct Unk108A54 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ void (*unk_40)(void* arg);
    /* 0x44 */ void (*unk_44)(void* arg);
    /* 0x48 */ char unk_48[0x38];
    /* 0x80 */ void* unk_80;
    /* 0x84 */ void* unk_84;
} Unk108A54;

extern "C" {

extern Unk108A54 D_006A3E14;

void FUN_00108a54(void) {
    if (D_006A3E14.unk_40 != NULL) {
        D_006A3E14.unk_40(D_006A3E14.unk_80);
    }
    if (D_006A3E14.unk_44 != NULL) {
        D_006A3E14.unk_44(D_006A3E14.unk_84);
    }
}
}
