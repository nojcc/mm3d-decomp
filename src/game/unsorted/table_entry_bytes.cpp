/* armcc 5.04 b82 matched TU. */
/* FUN_0060bd4c (0x60BD4C): looks up entry 2 of the table at +0x0 with FUN_001bd83c and returns its second byte, or 0
 * when there is none. FUN_0060bd74 (0x60BD74): looks up entry 2 of the table at +0x0 with FUN_001bd83c and returns
 * its third byte, or 0 when there is none. FUN_0060bd9c (0x60BD9C): looks up entry 0 of the table at +0x0 with
 * FUN_001bd83c and returns its second byte, signed, or 0 when there is none. FUN_0060c678 (0x60C678): looks up entry
 * 0 of the table at +0x18 with FUN_001bd83c and returns its low byte, or 1 when there is none. FUN_0060ea5c
 * (0x60EA5C): looks up entry 0 of the table at +0x4 with FUN_001bd83c and returns its low byte, or 60 when there is
 * none. FUN_0060eaf4 (0x60EAF4): looks up entry 2 of the table at +0x4 with FUN_001bd83c and returns its low byte,
 * or 0x40 when there is none. FUN_0060eb90 (0x60EB90): looks up entry 1 of the table at +0x4 with FUN_001bd83c and
 * returns its low byte, or 0x7F when there is none. FUN_00180544 (0x180544): looks up entry 1 of the table at +0x14
 * with FUN_001bd83c and returns its second byte, or 0 when there is none. FUN_00180594 (0x180594): looks up entry 2
 * of the table at +0x14 with FUN_001bd83c and returns its second byte, or 0 when there is none. FUN_00198cbc
 * (0x198CBC): looks up entry 2 of the table at +0x4 with FUN_001bd83c and returns its second byte, or 0 when there
 * is none. FUN_001bd5e0 (0x1BD5E0): looks up entry 0 of the table at +0x8 with FUN_001bd83c and returns its second
 * byte, or 0 when there is none. FUN_0060e9f4 (0x60E9F4): looks up entry 4 of the table at +0x4 with FUN_001bd83c
 * and returns its second byte, or 0 when there is none. FUN_0060eac8 (0x60EAC8): looks up entry 4 of the table at
 * +0x4 with FUN_001bd83c and returns its third byte, or 0 when there is none. Written from the game's code. */
#include "global.h"

typedef struct Unk60BD4C {
    /* 0x0 */ u32 unk_0;
} Unk60BD4C;

typedef struct Unk60C678 {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ u32 unk_18;
} Unk60C678;

typedef struct Unk60EA5C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk60EA5C;

typedef struct Unk180544 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14;
} Unk180544;

typedef struct Unk1BD5E0 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk1BD5E0;

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060bd4c(Unk60BD4C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_0, &value, 2)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060bd74(Unk60BD4C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_0, &value, 2)) {
        return 0;
    }
    return value >> 16;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

s8 FUN_0060bd9c(Unk60BD4C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_0, &value, 0)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060c678(Unk60C678* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_18, &value, 0)) {
        return 1;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060ea5c(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 0)) {
        return 60;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060eaf4(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 2)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060eb90(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 1)) {
        return 0x7F;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00180544(Unk180544* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 1)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00180594(Unk180544* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 2)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00198cbc(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 2)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_001bd5e0(Unk1BD5E0* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_8, &value, 0)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060e9f4(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 4)) {
        return 0;
    }
    return value >> 8;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060eac8(Unk60EA5C* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 4)) {
        return 0;
    }
    return value >> 16;
}
}
