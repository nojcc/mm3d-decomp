/* armcc 5.04 b82 matched TU. */
/* Global byte loads and pooled stores. No assert string names the file. */
#include "global.h"
#include "sdk/applet.h"
#include "unk_6b0840.h"

extern "C" {

extern char D_0063A9A4;
extern char D_0063B0D4;
extern char D_0063B4E4;
extern char D_0063B818;
extern char D_0063B860;
extern char D_0063B878;
extern char D_0063B9A0;
extern char D_0063B9B8;
extern char D_0063CC14;
extern char D_0063CCDC;
extern char D_00685A50;
extern char D_006A4030;
extern char D_006A4080;
extern char D_006A41B4;
extern char D_006A453C;
extern char D_006A454C;
extern char D_006B0838;
extern char D_006B08AC;
extern char D_006B08B0;
extern char D_006B08B4;
extern char D_006B08B8;
extern char D_006B094C;
extern char D_006B09B4;
void FUN_00105aec(uint8_t value) {
    *(uint8_t*)&D_006A4030 = value;
}

void FUN_00105e34(Unk63BB04* value) {
    D_006A3A48.unk_00 = value;
}

void FUN_00105e90(void* value) {
    D_006A39EC.unk_0 = value;
}

void FUN_001091f8(void* value) {
    *(void**)&D_006A41B4 = value;
}

void FUN_001131d0(void* value) {
    D_006A3F08 = value;
}

void FUN_001142b0(void* value) {
    D_006B0840.unk_C = value;
}

void FUN_00114fdc(void) {
    D_006B0818.unk_01 = 1;
}

void FUN_001150ac(u32 value) {
    D_006A3DF8.unk_18 = value;
}

void FUN_00115150(u32 value) {
    D_006A3DF8.appId = value;
}

void FUN_001151ac(void* value) {
    *(void**)&D_006A453C = value;
}

void FUN_0011642c(char* self) {
    *(void**)self = &D_0063CC14;
}

void FUN_0011643c(char* self) {
    *(void**)self = &D_0063CCDC;
}

uint32_t FUN_00123784(void) {
    return D_006A3DF8.unk_0A;
}

uint32_t FUN_00124698(void) {
    return D_006A3DF8.unk_05;
}

void FUN_001246a8(uint8_t value) {
    D_006A3DF8.unk_05 = value;
}

uint32_t FUN_001246b8(void) {
    return D_006A3DF8.unk_06;
}

void FUN_001246c8(uint8_t value) {
    D_006A3DF8.unk_06 = value;
}

void FUN_00124830(void) {
    D_006A3DF8.unk_01 = 1;
}

void FUN_00126558(char* self) {
    *(void**)self = &D_0063CC14;
}

void FUN_00126568(char* self) {
    *(void**)self = &D_0063CCDC;
}

void FUN_0012f858(uint8_t value) {
    D_006A3DF8.unk_0A = value;
}

uint32_t FUN_0012f868(void) {
    return D_006A3DF8.unk_0C;
}

void FUN_0012f878(uint8_t value) {
    D_006A3DF8.unk_0C = value;
}

void FUN_0012f888(void) {
    D_006A3DF8.unk_08 = 1;
}

void FUN_0012f8ac(void) {
    D_006A3DF8.unk_08 = 0;
}

void FUN_0012f8d0(uint8_t value) {
    D_006A3DF8.unk_0D = value;
}

void FUN_0012f8e0(void) {
    D_006A3DF8.unk_07 = 1;
}

void FUN_0012f918(void) {
    D_006A3DF8.unk_07 = 0;
}

void FUN_0012f92c(void) {
    D_006A3DF8.unk_09 = 1;
}

uint32_t FUN_0012fbfc(void) {
    return D_006A3DF8.unk_03;
}

void FUN_0012fc0c(uint8_t value) {
    D_006A3DF8.unk_04 = value;
}

void FUN_0012fc1c(uint8_t value) {
    D_006A3DF8.unk_03 = value;
}

void FUN_0012fe38(void) {
    D_006A3DF8.unk_03 = 0;
}

void FUN_0012febc(u32 value) {
    D_006A4540.unk_8 = value;
}

void FUN_0012fecc(void) {
    D_006A4540.unk_0 = 1;
}

void FUN_0012feec(uint8_t value) {
    D_006A4540.unk_1 = value;
}

void FUN_0012ff88(u32 value) {
    D_006A4540.unk_4 = value;
}

uint32_t FUN_0012ff98(void) {
    return D_006A3DF8.unk_02;
}

void FUN_001300b4(uint8_t value) {
    D_006A3DF8.unk_02 = value;
}

void FUN_001300c4(void) {
    D_006A3DF8.unk_02 = 0;
}

void FUN_00139208(void) {
    D_00656B8C.unk_0 = 1;
}

void FUN_00139390(uint8_t value) {
    *(uint8_t*)&D_00685A50 = value;
}

void FUN_001393d0(u32 value) {
    D_00656B9C = value;
}

void FUN_0013f428(u32 value) {
    D_006A3DF8.unk_10 = value;
}

uint32_t FUN_0013f438(void) {
    return D_006A3DF8.unk_0B;
}

void FUN_0013f448(uint8_t value) {
    D_006A3DF8.unk_0B = value;
}

void FUN_0013f668(void) {
    D_006A3DF8.unk_01 = 0;
}

void FUN_00140328(char* self) {
    *(void**)self = &D_0063B0D4;
}

void FUN_0015e8e8(void) {
    gCommonData.save.unk_14E0 = -1;
}

void FUN_0015e92c(void) {
    sKankyoData.unk_0D = 0;
}

void FUN_00170514(void* value) {
    D_00656B44.unk_18 = value;
}

uint32_t FUN_0017a7e8(void) {
    return D_006B0840.unk_3;
}

void FUN_0017e63c(uint8_t value) {
    sKankyoData.unk_02 = value;
}

uint32_t FUN_001b8398(void) {
    return sKankyoData.unk_02;
}

void FUN_0026991c(void* value) {
    D_007881D8.unk_758 = value;
}

void FUN_002af714(s32 value) {
    D_00667848.unk_10 = value;
}

uint32_t FUN_004a79bc(void) {
    return D_006890F4.unk_59;
}

void FUN_004bd598(uint8_t value) {
    D_006890F4.unk_5D = value;
}

uint32_t FUN_004dba18(void) {
    return gCommonData.unk_03523;
}

void FUN_004dba48(uint8_t value) {
    D_006890F4.unk_5E = value;
}

void FUN_005c3504(char* self) {
    *(void**)self = &D_0063A9A4;
}

void FUN_005d5eac(char* self) {
    *(void**)self = &D_0063B4E4;
}

void FUN_005dd610(char* self) {
    *(void**)self = &D_0063B818;
}

void FUN_005dde08(char* self) {
    *(void**)self = &D_0063B818;
}

void FUN_005de654(char* self) {
    *(void**)self = &D_0063B860;
}

void FUN_005de728(char* self) {
    *(void**)self = &D_0063B878;
}

void FUN_005df960(char* self) {
    *(void**)self = &D_0063B9A0;
}

void FUN_005dfa50(char* self) {
    *(void**)self = &D_0063B9B8;
}
}
