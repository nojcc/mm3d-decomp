/* armcc 5.04 b82 matched TU. */
/* FUN_004e1938 (0x4E1938): clears its sixteen entries, setting each one's kind to 2. Written from the game's code. */
#include "global.h"

struct Unk4E1938Entry {
    s32 kind;
    s32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    s16 unk_20;
    s16 unk_22;
};
struct Unk4E1938 {
    Unk4E1938Entry entries[16];
    char unk_240[0x20];
    u8 unk_260;
};

extern "C" {

void FUN_004e1938(Unk4E1938* self) {
    s32 i;

    self->unk_260 = 0;
    for (i = 0; i < 16; i++) {
        self->entries[i].kind = 2;
        self->entries[i].unk_08 = 0.0f;
        self->entries[i].unk_0C = 0.0f;
        self->entries[i].unk_10 = 0.0f;
        self->entries[i].unk_14 = 0.0f;
        self->entries[i].unk_18 = 0.0f;
        self->entries[i].unk_1C = 0.0f;
        self->entries[i].unk_04 = 0;
        self->entries[i].unk_22 = 0;
    }
}
}
