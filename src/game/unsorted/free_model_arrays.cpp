/* armcc 5.04 b82 matched TU. */
/* FUN_004f6af0 (0x4F6AF0): frees the 12 models from +0x200 with func_0048E654. FUN_0043f25c (0x43F25C): frees the 10
 * models from +0xF8C with FUN_00208e4c. FUN_0039a808 (0x39A808): releases each of the 3 models from +0x278 that is
 * set with FUN_00511728. FUN_00467ce4 (0x467CE4): frees each of the 4 models from +0x208 that is set with
 * func_0048E654. Written from the game's code. */
#include "global.h"

typedef struct Unk4F6AF0 {
    /* 0x000 */ char unk_000[0x200];
    /* 0x200 */ void* models[12];
} Unk4F6AF0;

typedef struct Unk43F25C {
    /* 0x000 */ char unk_000[0xF8C];
    /* 0xF8C */ void* models[10];
} Unk43F25C;

typedef struct Unk39A808 {
    /* 0x000 */ char unk_000[0x278];
    /* 0x278 */ void* models[3];
} Unk39A808;

typedef struct Unk467CE4 {
    /* 0x000 */ char unk_000[0x208];
    /* 0x208 */ void* models[4];
} Unk467CE4;

extern "C" {

void FUN_004f6af0(Unk4F6AF0* self) {
    s32 i;

    for (i = 0; i < 12; i++) {
        func_0048E654(&self->models[i]);
    }
}

void FUN_0043f25c(Unk43F25C* self) {
    s32 i;

    for (i = 0; i < 10; i++) {
        FUN_00208e4c(&self->models[i]);
    }
}

void FUN_00511728(void** model); // 0x511728

void FUN_0039a808(Unk39A808* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->models[i] != NULL) {
            FUN_00511728(&self->models[i]);
        }
    }
}

void FUN_00467ce4(Unk467CE4* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->models[i] != NULL) {
            func_0048E654(&self->models[i]);
        }
    }
}
}
