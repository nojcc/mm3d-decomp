/* armcc 5.04 b82 matched TU. */
/* FUN_004c3660 (0x4C3660): calls FUN_004e1938 with its argument when it is not NULL. FUN_001c0390 (0x1C0390): stores
 * its second argument at +0xC4 and, when it is not 0, calls FUN_00130c2c with both. FUN_001da138 (0x1DA138): calls
 * FUN_001dccc4 when the byte at +0xD is 0. FUN_00491be4 (0x491BE4): calls FUN_00491bf8 when the byte at +0xEA0 is
 * set. FUN_004a7014 (0x4A7014): calls FUN_004fa744 when the byte at +0x28C is set. FUN_0050301c (0x50301C): calls
 * FUN_00503030 when the word at +0x254 is 0. FUN_004d28f0 (0x4D28F0): calls FUN_0041505c when the byte at +0xBB of
 * the object at +0xBD0 is 0. FUN_005ef2a4 (0x5EF2A4): calls FUN_005dfd24 on its first word when the byte at +4 is
 * set. FUN_005ef304 (0x5EF304): calls FUN_005dfddc with its first word and its argument when the byte at +4 is set.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1C0390 {
    /* 0x0 */ char unk_0[0xC4];
    /* 0xC4 */ void* unk_C4;
} Unk1C0390;

typedef struct Unk1DA138 {
    /* 0x0 */ char unk_0[0xD];
    /* 0xD */ u8 unk_D;
} Unk1DA138;

typedef struct Unk491BE4 {
    /* 0x0 */ char unk_0[0xEA0];
    /* 0xEA0 */ u8 unk_EA0;
} Unk491BE4;

typedef struct Unk4A7014 {
    /* 0x0 */ char unk_0[0x28C];
    /* 0x28C */ u8 unk_28C;
} Unk4A7014;

typedef struct Unk50301C {
    /* 0x0 */ char unk_0[0x254];
    /* 0x254 */ void* unk_254;
} Unk50301C;

typedef struct Unk4D28F0Obj {
    /* 0x0 */ char unk_0[0xBB];
    /* 0xBB */ u8 unk_BB;
} Unk4D28F0Obj;

typedef struct Unk4D28F0 {
    /* 0x0 */ char unk_0[0xBD0];
    /* 0xBD0 */ Unk4D28F0Obj* unk_BD0;
} Unk4D28F0;

typedef struct Unk5EF2A4 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ u8 unk_4;
} Unk5EF2A4;

extern "C" {

void FUN_004e1938(void* p); // 0x4E1938

void FUN_004c3660(void* p) {
    if (p != NULL) {
        FUN_004e1938(p);
    }
}

void FUN_00130c2c(Unk1C0390* self, void* p); // 0x130C2C

void FUN_001c0390(Unk1C0390* self, void* p) {
    self->unk_C4 = p;
    if (p != NULL) {
        FUN_00130c2c(self, p);
    }
}

void FUN_001dccc4(Unk1DA138* self); // 0x1DCCC4

void FUN_001da138(Unk1DA138* self) {
    if (self->unk_D == 0) {
        FUN_001dccc4(self);
    }
}

void FUN_00491bf8(Unk491BE4* self); // 0x491BF8

void FUN_00491be4(Unk491BE4* self) {
    if (self->unk_EA0) {
        FUN_00491bf8(self);
    }
}

void FUN_004fa744(Unk4A7014* self, PlayState* play); // 0x4FA744

void FUN_004a7014(Unk4A7014* self, PlayState* play) {
    if (self->unk_28C) {
        FUN_004fa744(self, play);
    }
}

void FUN_00503030(Unk50301C* self, PlayState* play); // 0x503030

void FUN_0050301c(Unk50301C* self, PlayState* play) {
    if (self->unk_254 == NULL) {
        FUN_00503030(self, play);
    }
}

void FUN_0041505c(Unk4D28F0* self, PlayState* play); // 0x41505C

void FUN_004d28f0(Unk4D28F0* self, PlayState* play) {
    if (self->unk_BD0->unk_BB == 0) {
        FUN_0041505c(self, play);
    }
}

void FUN_005dfd24(void* p); // 0x5DFD24

void FUN_005ef2a4(Unk5EF2A4* self) {
    if (self->unk_4) {
        FUN_005dfd24(self->unk_0);
    }
}

void FUN_005dfddc(void* p, void* arg); // 0x5DFDDC

void FUN_005ef304(Unk5EF2A4* self, void* arg) {
    if (self->unk_4) {
        FUN_005dfddc(self->unk_0, arg);
    }
}
}
