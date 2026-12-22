/* armcc 5.04 b82 matched TU. */
/* FUN_001bd60c (0x1BD60C): reads a word with FUN_001bd83c from +0x8 (with 1), returning it, or 0 when it fails.
 * FUN_001bd68c (0x1BD68C): reads a word with FUN_001bd83c from +0xC (with 0), returning it, or 0 when it fails.
 * FUN_001c6798 (0x1C6798): reads a word with FUN_001bd83c from +0x4 (with 1), returning it, or 0 when it fails.
 * FUN_0060c638 (0x60C638): reads a word with FUN_001bd83c from +0x18 (with 2), returning it, or 0 when it fails.
 * FUN_0060c658 (0x60C658): reads a word with FUN_001bd83c from +0x18 (with 1), returning it, or 0 when it fails.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1BD60C {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk1BD60C;

typedef struct Unk1BD68C {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk1BD68C;

typedef struct Unk1C6798 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk1C6798;

typedef struct Unk60C638 {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ u32 unk_18;
} Unk60C638;

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u32 FUN_001bd60c(Unk1BD60C* self) {
    u32 value;

    if (FUN_001bd83c(&self->unk_8, &value, 1)) {
        return value;
    }
    return 0;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u32 FUN_001bd68c(Unk1BD68C* self) {
    u32 value;

    if (FUN_001bd83c(&self->unk_C, &value, 0)) {
        return value;
    }
    return 0;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u32 FUN_001c6798(Unk1C6798* self) {
    u32 value;

    if (FUN_001bd83c(&self->unk_4, &value, 1)) {
        return value;
    }
    return 0;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u32 FUN_0060c638(Unk60C638* self) {
    u32 value;

    if (FUN_001bd83c(&self->unk_18, &value, 2)) {
        return value;
    }
    return 0;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u32 FUN_0060c658(Unk60C638* self) {
    u32 value;

    if (FUN_001bd83c(&self->unk_18, &value, 1)) {
        return value;
    }
    return 0;
}
}
