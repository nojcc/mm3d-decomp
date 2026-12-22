/* armcc 5.04 b82 matched TU. */
/* FUN_005f3ee4 (0x5F3EE4): stores D_0063C2B8 in the first word of FUN_005fd870's object and 0xFF in its byte at
 * +0x178. FUN_005f8acc (0x5F8ACC): stores D_0063C598 in the first word of FUN_005fd870's object and clears its byte
 * at +0x170. FUN_005f5030 (0x5F5030): stores D_0063C2F0 in the first word of FUN_005fd870's object and clears its
 * words at +0x170 and +0x174. FUN_005f9c90 (0x5F9C90): stores D_0063C644 in the first word of FUN_005fd870's object,
 * clears its byte at +0x170 and its word at +0x174. FUN_005f3dd0 (0x5F3DD0): stores D_0063C288 in the first word of
 * FUN_005fd870's object, clears its byte at +0x170 and its words at +0x174 and +0x178. FUN_005f5748 (0x5F5748):
 * stores D_0063C35C in the first word of FUN_005fd870's object, clears its bytes at +0x170 and +0x171 and its words
 * at +0x174 and +0x178. FUN_005f5850 (0x5F5850): stores D_0063C38C in the first word of FUN_005fd870's object and
 * clears its words at +0x170 to +0x17C. FUN_005f88b8 (0x5F88B8): stores D_0063C568 in the first word of
 * FUN_005fd870's object and clears its words at +0x170 to +0x180. Written from the game's code. */
#include "global.h"

extern "C" {

void* FUN_005fd870(void); // 0x5FD870
extern char D_0063C2B8;

void FUN_005f3ee4(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063C2B8;
    result[0x178] = 0xFF;
}

extern char D_0063C598;

void FUN_005f8acc(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063C598;
    result[0x170] = 0;
}

extern char D_0063C2F0;

void FUN_005f5030(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x170) = 0;
    *(void**)result = &D_0063C2F0;
    *(u32*)(result + 0x174) = 0;
}

extern char D_0063C644;

void FUN_005f9c90(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063C644;
    result[0x170] = 0;
    *(u32*)(result + 0x174) = 0;
}

extern char D_0063C288;

void FUN_005f3dd0(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063C288;
    result[0x170] = 0;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
}

extern char D_0063C35C;

void FUN_005f5748(void) {
    u8* result = (u8*)FUN_005fd870();

    *(void**)result = &D_0063C35C;
    result[0x170] = 0;
    result[0x171] = 0;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
}

extern char D_0063C38C;

void FUN_005f5850(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x170) = 0;
    *(void**)result = &D_0063C38C;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
}

extern char D_0063C568;

void FUN_005f88b8(void) {
    u8* result = (u8*)FUN_005fd870();

    *(u32*)(result + 0x170) = 0;
    *(void**)result = &D_0063C568;
    *(u32*)(result + 0x174) = 0;
    *(u32*)(result + 0x178) = 0;
    *(u32*)(result + 0x17C) = 0;
    *(u32*)(result + 0x180) = 0;
}
}
