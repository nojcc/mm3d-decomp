/* armcc 5.04 b82 matched TU. */
/* FUN_004fd7b0 (0x4FD7B0): returns D_006890F4's float at +0x30. FUN_004fd7a0 (0x4FD7A0): returns D_006890F4's float
 * at +0x2C. FUN_0051101c (0x51101C): returns D_006890F4's halfword at +0x50 as a float. FUN_00511034 (0x511034):
 * returns D_006890F4's halfword at +0x52 as a float. FUN_001775bc (0x1775BC): sets D_006890F4's float at +0x24.
 * FUN_004dba38 (0x4DBA38): returns D_006890F4's float at +0x24. FUN_00177aec (0x177AEC): returns the float at +0x18
 * of D_006890F4's table, or 1 without one. Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_004fd7b0(void) {
    return D_006890F4.unk_30;
}

f32 FUN_004fd7a0(void) {
    return D_006890F4.unk_2C;
}

f32 FUN_0051101c(void) {
    return D_006890F4.unk_50;
}

f32 FUN_00511034(void) {
    return D_006890F4.unk_52;
}

void FUN_001775bc(f32 value) {
    D_006890F4.unk_24 = value;
}

f32 FUN_004dba38(void) {
    return D_006890F4.unk_24;
}

f32 FUN_00177aec(void) {
    return (D_006890F4.table != NULL) ? D_006890F4.table->unk_18 : 1.0f;
}
}
