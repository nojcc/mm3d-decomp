/* armcc 5.04 b82 matched TU. */
/* FUN_0012947c (0x12947C): sets the byte at +0x3C of the object at +0x9C of D_007B2700 for N of -1, else the byte at +1
 * of entry N (0x1C bytes each) of the array at +0x18 one entry back, when there is one. Written from the game's code.
 */
#include "global.h"

typedef struct Unk12947CEntry {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x1A];
} Unk12947CEntry;

typedef struct Unk12947CObj {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ Unk12947CEntry* entries;
    /* 0x1C */ char unk_1C[0x20];
    /* 0x3C */ u8 unk_3C;
} Unk12947CObj;

typedef struct Unk12947C {
    /* 0x0 */ char unk_0[0x9C];
    /* 0x9C */ Unk12947CObj* unk_9C;
} Unk12947C;

extern "C" {

extern Unk12947C D_007B2700;

void FUN_0012947c(s32 index) {
    Unk12947CObj* obj = D_007B2700.unk_9C;

    if (obj != NULL) {
        if (index == -1) {
            obj->unk_3C = 1;
        } else {
            obj->entries[index - 1].unk_01 = 1;
        }
    }
}
}
