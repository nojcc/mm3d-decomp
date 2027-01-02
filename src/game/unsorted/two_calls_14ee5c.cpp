/* armcc 5.04 b82 matched TU. */
/* FUN_0014ee28 (0x14EE28): calls FUN_00167c8c on +0xCB1C and FUN_001421c8 on +0xCAC0, then FUN_0014ee5c with 1 and with
 * 0.
 * FUN_0014ee5c (0x14EE5C): fills lane 4 (value not 0) or lane 7 with each color of that list in turn, or with opaque
 * black when the list is empty. Written from the game's code. */
#include "global.h"
#include "unk_157d20.h"
#include "grezzo/class_0063a708.h"

typedef struct Unk14EE28 {
    /* 0x0000 */ char unk_0000[0xCAC0];
    /* 0xCAC0 */ char unk_CAC0[0x5C];
    /* 0xCB1C */ Unk157D20 unk_CB1C;
} Unk14EE28; // PlayState, whose header has no field at either

extern "C" {

void FUN_0014ee5c(s32 value); // 0x14EE5C

void FUN_0014ee28(Unk14EE28* self) {
    FUN_00167c8c(&self->unk_CB1C);
    FUN_001421c8(self->unk_CAC0);
    FUN_0014ee5c(1);
    FUN_0014ee5c(0);
}

void FUN_0014ee5c(s32 value) {
    Color_RGBAf black;

    black.r = 0.0f;
    black.g = 0.0f;
    black.b = 0.0f;
    black.a = 1.0f;

    if (value) {
        if (D_00687C2C.unk_0 > 0) {
            for (s32 i = 0; i < D_00687C2C.unk_0; i++) {
                func_00179AE8(FUN_00175a88(), 4, &D_0079BBCC[0][i].color, 10000);
            }
        } else {
            func_00179AE8(FUN_00175a88(), 4, &black, 10000);
        }
    } else {
        if (D_00687C2C.unk_4 > 0) {
            for (s32 i = 0; i < D_00687C2C.unk_4; i++) {
                func_00179AE8(FUN_00175a88(), 7, &D_0079BBCC[1][i].color, 10000);
            }
        } else {
            func_00179AE8(FUN_00175a88(), 7, &black, 10000);
        }
    }
}
}
