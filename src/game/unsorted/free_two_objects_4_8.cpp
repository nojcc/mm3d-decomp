/* armcc 5.04 b82 matched TU. */
/* FUN_0017e448 (0x17E448): destroys the two objects it owns and gives them back to the heap D_0072F7F0. Written
 * from the game's code. */
#include "global.h"

struct Unk194E44;

struct Unk17E448Object {
    virtual ~Unk17E448Object();
};

struct Unk17E448 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk194E44* unk_4;
    /* 0x8 */ Unk17E448Object* unk_8;
};

extern "C" {

Unk194E44* FUN_00194e44(Unk194E44* self); // 0x194E44: frees its block and clears it

void FUN_0017e448(Unk17E448* self) {
    if (self->unk_8 != NULL) {
        self->unk_8->~Unk17E448Object();
        FUN_001dace8(D_0072F7F0, self->unk_8);
        self->unk_8 = NULL;
    }
    if (self->unk_4 != NULL) {
        FUN_00194e44(self->unk_4);
        FUN_001dace8(D_0072F7F0, self->unk_4);
        self->unk_4 = NULL;
    }
}
}
