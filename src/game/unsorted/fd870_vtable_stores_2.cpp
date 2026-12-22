/* armcc 5.04 b82 matched TU. */
/* FUN_005f8438 (0x5F8438): stores D_0063C4A4 in the first word of FUN_005fd870's object and clears some of its
 * fields. FUN_00602094 (0x602094): stores D_0063CC30 in the first word of FUN_005fd870's object and clears some of
 * its fields. FUN_005f3478 (0x5F3478): stores D_0063C228 in the first word of FUN_005fd870's object and clears some
 * of its fields. FUN_005f6b98 (0x5F6B98): stores D_0063C3BC in the first word of FUN_005fd870's object and clears
 * some of its fields. FUN_005f2900 (0x5F2900): stores D_0063C168 in the first word of FUN_005fd870's object and
 * clears some of its fields. Written from the game's code. */
#include "global.h"

extern "C" {

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063C4A4;

void FUN_005f8438(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x170) = 0;
    *(void**)result = &D_0063C4A4;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
    *(u32*)(result + 0x180) = 0;
    *(u32*)(result + 0x184) = 0;
}

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063CC30;

void FUN_00602094(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063CC30;
    result[0x170] = 0;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
    *(u32*)(result + 0x194) = 0;
    *(u32*)(result + 0x1C8) = 0;
}

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063C228;

void FUN_005f3478(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x170) = 0;
    *(void**)result = &D_0063C228;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
    *(u32*)(result + 0x180) = 0;
    *(u32*)(result + 0x184) = 0;
    *(u32*)(result + 0x188) = 0;
}

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063C3BC;

void FUN_005f6b98(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x238) = 0;
    *(void**)result = &D_0063C3BC;
    *(u32*)(result + 0x23C) = 0;
    result[0x260] = 0;
    *(u32*)(result + 0x170) = 0;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
}

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063C168;

void FUN_005f2900(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x174) = 0;
    *(void**)result = &D_0063C168;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
    *(u32*)(result + 0x180) = 0;
    *(u32*)(result + 0x184) = 0;
    *(u32*)(result + 0x1E0) = 0;
    *(u32*)(result + 0x1E4) = 0;
    *(u32*)(result + 0x2D8) = 0;
    result[0x2DC] = 0;
}
}
