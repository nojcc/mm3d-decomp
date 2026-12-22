#ifndef UNK_7C2A54_H
#define UNK_7C2A54_H

#include "types.h"

// A counter and whether it is on.
typedef struct Unk7C2A54 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u8 active;
    /* 0x19 */ u8 count;
} Unk7C2A54;

extern "C" {
extern Unk7C2A54 D_007C2A54;
}

#endif
