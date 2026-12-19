/* armcc 5.04 b82 matched TU. */
/* Stores an address into the pointer a call returns. No assert string names the file. */
#include "global.h"

extern "C" {

void* FUN_001786b4(void);
void* FUN_005a1bfc(void);
void* FUN_005d811c(void* block);
void* FUN_005fd870(void);
void* FUN_006011a0(void);

extern char D_0063A094;
extern char D_0063A240;
extern char D_0063A268;
extern char D_0063A8AC;
extern char D_0063B5E0;
extern char D_0063C1C8;
extern char D_0063C1F8;
extern char D_0063C258;
extern char D_0063C328;
extern char D_0063C3F0;
extern char D_0063C470;
extern char D_0063C508;
extern char D_0063C70C;
extern char D_0063CDBC;

void FUN_0012c024(void) {
    void* result = FUN_001786b4();
    *(void**)result = &D_0063A094;
}

void FUN_001b3878(void) {
    void* result = FUN_001786b4();
    *(void**)result = &D_0063A240;
}

void FUN_005a5370(void) {
    void* result = FUN_001786b4();
    *(void**)result = &D_0063A268;
}

void FUN_005c2b20(void) {
    void* result = FUN_005a1bfc();
    *(void**)result = &D_0063A8AC;
}

struct Unk63B5E0* FUN_005d8da4(void* block) {
    void* result = FUN_005d811c(block);
    *(void**)result = &D_0063B5E0;
    return (struct Unk63B5E0*)result;
}

void FUN_005f31e8(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C1C8;
}

void FUN_005f3310(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C1F8;
}

void FUN_005f3c90(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C258;
}

void FUN_005f567c(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C328;
}

void FUN_005f6c80(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C3F0;
}

void FUN_005f82b4(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C470;
}

void FUN_005f874c(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C508;
}

void FUN_005fb2e0(void) {
    void* result = FUN_005fd870();
    *(void**)result = &D_0063C70C;
}

void FUN_00603348(void) {
    void* result = FUN_006011a0();
    *(void**)result = &D_0063CDBC;
}
}
