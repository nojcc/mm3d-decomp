/* armcc 5.04 b82 matched TU. */
/* FUN_001c0280 (0x1C0280): stops the sound at +0xC0 and starts another in its place. Written from the game's code. */
#include "global.h"

typedef struct Unk1C0280S {
    /* 0x000 */ char unk_000[0x138];
    /* 0x138 */ u32 unk_138;
} Unk1C0280S;

typedef struct Unk1C0280 {
    /* 0x00 */ char unk_00[0xC0];
    /* 0xC0 */ void* sound;
    /* 0xC4 */ char unk_C4[0x18];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ char unk_E0[0x4];
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ char unk_E5[0x7];
    /* 0xEC */ Unk1C0280S* unk_EC;
    /* 0xF0 */ char unk_F0[0x8];
    /* 0xF8 */ u32 unk_F8;
} Unk1C0280;

extern "C" {

u8 FUN_001c0280(Unk1C0280* self, s32 id, s32 arg) {
    if (self->sound != NULL) {
        FUN_00193e1c(self->sound, 0);
    }
    s32 ok = FUN_0017bf64(self, (s32)&self->sound, id, arg);
    self->unk_DC = id;
    self->unk_E4 = 0;
    if (self->unk_EC != NULL) {
        self->unk_F8 = self->unk_EC->unk_138;
    }
    FUN_001b311c(self);
    return ok;
}
}
