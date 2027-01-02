/* armcc 5.04 b82 matched TU. */
/* Loads one word from a global. No assert string names the file. */
#include "global.h"
#include "sdk/applet.h"
#include "sdk/ipc.h"
#include "unk_6a41c4.h"
#include "unk_7c2a54.h"

extern "C" {

uint32_t FUN_00105e44(void) {
    return D_006A3A48.unk_18;
}

ThreadLocalStorage* FUN_00114328(void) {
    return D_006A404C.unk_4;
}

void* FUN_001156f4(void) {
    return D_006A3A48.unk_0C;
}

uint32_t FUN_00123750(void) {
    return D_006A3DF8.unk_18;
}

uint32_t FUN_00132b0c(void) {
    return D_006A41C4.unk_4;
}

uint32_t FUN_0013f458(void) {
    return D_006A3DF8.appId;
}

struct Unk140E10* FUN_00140640(void) {
    return D_006A3A48.unk_08;
}

void* FUN_00154254(void) {
    return D_006B0818.unk_1C;
}

uint32_t FUN_00154294(void) {
    return D_006A3DF8.unk_10;
}

void* FUN_0017a9b8(void) {
    return D_006A403C.linear;
}

uint32_t FUN_00192c60(void) {
    return D_006A403C.linearSize;
}

uint32_t FUN_0019346c(void) {
    return D_007C2754.unk_32C;
}

void* FUN_001d2088(void) {
    return D_00656B8C.unk_4;
}

struct Unk1D6F7C* FUN_001d6f7c(void) {
    return D_006A3A48.unk_04;
}

void* FUN_001da234(void) {
    return D_006A3A48.unk_14;
}

uint32_t FUN_001df8b8(void) {
    return D_006A3A48.unk_24;
}

Unk1097F4* FUN_001f19e8(void) {
    return D_006A3A48.unk_20;
}

void* FUN_001fc258(void) {
    return D_0066AB3C.unk_0;
}

s32 FUN_0021fddc(void) {
    return sPlayerItemChangeInfo[PLAYER_ITEM_CHG_13].anim;
}

struct Unk168600* FUN_002371a4(void) {
    return D_0066AB3C.unk_4;
}

uint32_t FUN_0048c858(void) {
    return (uint32_t)D_00687DDC.unk_4;
}

uint32_t FUN_004db804(void) {
    return (uint32_t)D_0066AB3C.unk_8;
}
}
