/* armcc 5.04 b82 matched TU. */
/* FUN_001d69b4 (0x1D69B4): ends a voice: takes it off the list and tells its owner. Written from the game's code. */
#include "global.h"

struct Unk1D69B4;
typedef void (*Unk1D69B4Func)(struct Unk1D69B4* self, s32 event, void* arg);
typedef struct Unk1D69B4 {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ void* unk_08;
    /* 0x0C */ Unk1D69B4Func callback;
    /* 0x10 */ void* arg;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ char unk_16[0x1];
    /* 0x17 */ u8 unk_17;
} Unk1D69B4;

extern "C" {

void FUN_001d69b4(void* mgr, Unk1D69B4* voice) {
    voice->unk_00 = NULL;
    voice->unk_17 = 0;
    voice->unk_15 = 0;
    voice->unk_08 = NULL;
    FUN_001d6ef4(FUN_001cca4c(), voice);
    voice->unk_14 = 0;
    if (voice->callback != NULL) {
        voice->callback(voice, 3, voice->arg);
    }
}
}
