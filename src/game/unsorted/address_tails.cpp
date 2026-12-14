/* armcc 5.04 b82 matched TU. */
/* Loads an address and tail-calls. No assert string names the file. */
#include "global.h"

extern "C" {

extern char D_006A4080;
extern char D_006A4528;
extern char D_007C1704;
extern char D_007C1754;
extern char D_007C8F24;
extern char D_007C92B8;

void FUN_0013d418(char* arg);
uint32_t FUN_0017adec(char* self);
void FUN_001517c0(char* arg);
void FUN_0016209c(char* arg);
void FUN_00162ec0(char* arg);
void FUN_0017a82c(char* arg);
void FUN_0017adcc(char* arg);
void FUN_0017b108(char* arg);
void FUN_005cfdf0(char* arg);
void FUN_005d03e4(char* arg);

void FUN_001514c4(void) {
    FUN_0013d418(&D_006A4080);
}

void FUN_00151f50(void* address, void* self) {
    FUN_00162ec0(&D_007C92B8);
}

void FUN_00154560(void) {
    FUN_0016209c(&D_006A4528);
}

void FUN_0015456c(void) {
    FUN_0017a82c(&D_006A4528);
}

void FUN_001547d4(void) {
    FUN_001517c0(&D_006A4528);
}

void FUN_00162984(void) {
    FUN_0017adcc(&D_007C1704);
}

void FUN_00162ee4(void) {
    FUN_0017b108(&D_007C1754);
}

void FUN_00162ef0(void) {
    FUN_0017adec(&D_007C1704);
}

void FUN_005d0e28(void) {
    FUN_005d03e4((char*)0x408);
}

void FUN_005fcf80(void) {
    Audio_PlaySfx(0x010007F5);
}

void FUN_0061b5d8(void) {
    FUN_005cfdf0(&D_007C8F24);
}
}
