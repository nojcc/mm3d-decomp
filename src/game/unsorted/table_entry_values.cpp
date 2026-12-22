/* armcc 5.04 b82 matched TU. */
/* FUN_0016a3f8 (0x16A3F8): looks up entry 31 of the table at +0x14 with FUN_001bd83c and returns its value, or -1
 * when there is none. FUN_00180520 (0x180520): looks up entry 1 of the table at +0x14 with FUN_001bd83c and returns
 * its value, or 0 when there is none. FUN_00180570 (0x180570): looks up entry 17 of the table at +0x14 with
 * FUN_001bd83c and returns its value, or 0 when there is none. FUN_0060bc04 (0x60BC04): looks up entry 2 of the
 * table at +0x0 with FUN_001bd83c and returns its low byte, or 0x40 when there is none. FUN_0060bdc4 (0x60BDC4):
 * looks up entry 0 of the table at +0x0 with FUN_001bd83c and returns its low byte, or 0x40 when there is none.
 * FUN_001805c0 (0x1805C0): looks up entry 2 of the table at +0x14 with FUN_001bd83c and returns its low byte, or
 * 0x40 when there is none. FUN_00198c94 (0x198C94): looks up entry 0 of the table at +0x4 with FUN_001bd83c and
 * returns its low byte, or 0x40 when there is none. FUN_00198ce8 (0x198CE8): looks up entry 2 of the table at +0x4
 * with FUN_001bd83c and returns its low byte, or 0x40 when there is none. FUN_00198d84 (0x198D84): looks up entry 1
 * of the table at +0x4 with FUN_001bd83c and returns its low byte, or 0x60 when there is none. FUN_001bd5b8
 * (0x1BD5B8): looks up entry 0 of the table at +0x8 with FUN_001bd83c and returns its low byte, or 0x40 when there
 * is none. FUN_001bd6ac (0x1BD6AC): looks up entry 1 of the table at +0xC with FUN_001bd83c and returns its low
 * byte, or 0x40 when there is none. Written from the game's code. */
#include "global.h"

typedef struct Unk16A3F8 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14;
} Unk16A3F8;

typedef struct Unk60BC04 {
    /* 0x0 */ u32 unk_0;
} Unk60BC04;

typedef struct Unk198C94 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk198C94;

typedef struct Unk1BD5B8 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk1BD5B8;

typedef struct Unk1BD6AC {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk1BD6AC;

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

s32 FUN_0016a3f8(Unk16A3F8* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 31)) {
        return -1;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00180520(Unk16A3F8* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 1)) {
        return 0;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

bool FUN_00180570(Unk16A3F8* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 17)) {
        return 0;
    }
    return value & 1;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060bc04(Unk60BC04* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_0, &value, 2)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_0060bdc4(Unk60BC04* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_0, &value, 0)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_001805c0(Unk16A3F8* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_14, &value, 2)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00198c94(Unk198C94* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 0)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00198ce8(Unk198C94* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 2)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_00198d84(Unk198C94* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 1)) {
        return 0x60;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_001bd5b8(Unk1BD5B8* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_8, &value, 0)) {
        return 0x40;
    }
    return value;
}

s32 FUN_001bd83c(u32* p, u32* out, s32 key); // 0x1BD83C

u8 FUN_001bd6ac(Unk1BD6AC* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_C, &value, 1)) {
        return 0x40;
    }
    return value;
}
}
