/* armcc 5.04 b82 matched TU. */
/* FUN_00180420: NULL when the byte at +0x8 is clear, else what FUN_00199584 (src/game/unsorted/self_plus_word.cpp)
 * gives for the file pointer at +0x4: the file plus its own offset word at +0x4. Called from 0x165E84 and 0x16639C.
 * Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" {

char* FUN_00199584(char* self); // 0x199584

struct Unk180420 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ char* file;
    /* 0x8 */ u8 isLoaded;
};

char* FUN_00180420(Unk180420* self) {
    if (!self->isLoaded) {
        return NULL;
    }
    return FUN_00199584(self->file);
}
}
