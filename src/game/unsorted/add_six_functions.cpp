/* armcc 5.04 b82 matched TU. */
/* FUN_00110eb4 (0x110EB4): adds six functions to its table of twenty, each when there is room. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk110EB4Func)(void);

typedef struct Unk110EB4 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s32 count;
    /* 0x8 */ Unk110EB4Func funcs[20];
} Unk110EB4;

static inline void Unk110EB4_Add(Unk110EB4* self, Unk110EB4Func func) {
    if (self->count != 20) {
        self->funcs[self->count] = func;
        self->count++;
    }
}

extern "C" {

void FUN_00110eb4(Unk110EB4* self) {
    Unk110EB4_Add(self, FUN_0011ea34);
    Unk110EB4_Add(self, FUN_0011ee4c);
    Unk110EB4_Add(self, (Unk110EB4Func)FUN_0011e700);
    Unk110EB4_Add(self, FUN_0011ed3c);
    Unk110EB4_Add(self, FUN_0011e720);
    Unk110EB4_Add(self, FUN_0011e88c);
}
}
