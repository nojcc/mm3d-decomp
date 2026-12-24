/* armcc 5.04 b82 matched TU. */
/* FUN_005d5a8c (0x5D5A8C): whether a voice of the given priority may start. Written from the game's code. */
#include "global.h"

typedef struct Unk5D5A8C {
    /* 0x00 */ s32 count;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 max;
} Unk5D5A8C;

typedef struct Unk5D5A8CV {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ char unk_54[0x45];
    /* 0x99 */ u8 unk_99;
} Unk5D5A8CV;

extern "C" {

bool FUN_005d5a8c(Unk5D5A8C* self, s32 priority) {
    if (self->max == 0) {
        return false;
    }
    if (self->max <= self->count) {
        Unk5D5A8CV* voice = (Unk5D5A8CV*)FUN_005d5ae0(self);

        if (voice == NULL) {
            return false;
        }
        if (CLAMP(voice->unk_99 + voice->unk_50, 0, 127) > priority) {
            return false;
        }
    }
    return true;
}
}
