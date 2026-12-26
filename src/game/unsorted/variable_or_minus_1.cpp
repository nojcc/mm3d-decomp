/* armcc 5.04 b82 matched TU. */
/* FUN_0060bbc4 (0x60BBC4): gives the halfword FUN_0060d2ec returns for an index, or -1 while the byte at +0x98 is
 * 0. Written from the game's code. */
#include "global.h"
#include "sound/voice.h"
#include "unk_weak_ref.h"

typedef struct Unk60BBC4 {
    /* 0x000 */ char unk_000[0x98];
    /* 0x098 */ u8 unk_098;
    /* 0x099 */ char unk_099[0x8B];
    /* 0x124 */ Unk1B5E04 voice;
} Unk60BBC4;

extern "C" {

s32 FUN_0060bbc4(void* obj, s32 arg1, s16* out) {
    Unk60BBC4* self = (Unk60BBC4*)obj;
    s32 value;

    if (self->unk_098 != 0) {
        value = FUN_0060d2ec(&self->voice, arg1);
    } else {
        value = -1;
    }
    *out = value;
    return true;
}
}
