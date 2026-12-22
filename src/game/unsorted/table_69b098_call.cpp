/* armcc 5.04 b82 matched TU. */
/* FUN_0016eb0c (0x16EB0C): when the byte at +7 of its second argument is set, calls the function at +0xC of entry N (16
 * bytes each) of the table at 0x69B098, where N is its byte at +0x14A. Written from the game's code. */
#include "global.h"

typedef struct Unk16EB0CArg {
    /* 0x0 */ char unk_0[0x7];
    /* 0x7 */ u8 unk_7;
} Unk16EB0CArg;

typedef struct Unk16EB0C {
    /* 0x000 */ char unk_000[0x14A];
    /* 0x14A */ u8 unk_14A;
} Unk16EB0C;

typedef struct Unk69B098Entry {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ void (*unk_C)(Unk16EB0C* self, Unk16EB0CArg* arg);
} Unk69B098Entry;

extern "C" {

extern Unk69B098Entry D_0069B098[];

void FUN_0016eb0c(Unk16EB0C* self, Unk16EB0CArg* arg) {
    if (arg->unk_7) {
        D_0069B098[self->unk_14A].unk_C(self, arg);
    }
}
}
