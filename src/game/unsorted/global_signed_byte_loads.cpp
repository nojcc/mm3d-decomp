/* armcc 5.04 b82 matched TU. */
/* Returns a signed byte from a global. FUN_00406420 (0x406420) returns whether the byte FUN_004645f8 returns is
 * other than -1. No assert string names the file. */
#include "global.h"
#include "sdk/applet.h"
#include "unk_6a3e14.h"
#include "unk_6a3ea4.h"
#include "unk_6a41c4.h"

extern "C" {

extern char D_0068D540;
extern char D_006B083C;

s32 FUN_00108a8c(void) {
    return D_006A3DF8.unk_00;
}

s32 FUN_0012384c(void) {
    return D_006A3DF8.unk_09;
}

s32 FUN_0012ea98(void) {
    return *(s8*)&D_006B083C;
}

s32 FUN_0012f804(void) {
    return D_006A3DD8.unk_2;
}

s32 FUN_0012f89c(void) {
    return D_006A3DF8.unk_08;
}

s32 FUN_0012f8c0(void) {
    return D_006A3DF8.unk_0D;
}

s32 FUN_0012f908(void) {
    return D_006A3DF8.unk_07;
}

s32 FUN_001303c0(void) {
    return D_006A3DF8.unk_01;
}

s32 FUN_00132afc(void) {
    return D_006A41C4.unk_0;
}

s32 FUN_0013f384(void) {
    return D_006B0818.unk_01;
}

s32 FUN_0013f418(void) {
    return D_006A3E14.unk_00;
}

s32 FUN_00154010(void) {
    return D_006B0818.unk_00;
}

s32 FUN_00154244(void) {
    return D_006B0818.unk_02;
}

s32 FUN_00162258(void) {
    return D_006A4048;
}

s32 FUN_0016528c(void) {
    return D_006A40A8.unk_1;
}

s32 FUN_001b2548(void) {
    return D_006890F4.unk_56;
}

s32 FUN_001b2650(void) {
    return *(s8*)&D_0068D540;
}

s32 FUN_001c12b0(void) {
    return D_006A3EA4.loaded;
}

s32 FUN_001ceff4(void) {
    return sKankyoData.isTimeStopped;
}

s32 FUN_004645f8(void) {
    return gCommonData.save.unk_14E0;
}

s32 FUN_00406420(void) {
    return gCommonData.save.unk_14E0 != -1;
}

s32 FUN_004bd588(void) {
    return D_006890F4.unk_5A;
}

s32 FUN_004ec6cc(void) {
    return D_006890F4.unk_58;
}
}
