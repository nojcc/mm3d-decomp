/* armcc 5.04 b82 matched TU. */
/* Adds, zeroing stores, and a nonzero test. No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063c740.h"

// FUN_001f202c (0x1F202C)
Unk1F202C::Unk1F202C() : unk_0(0), unk_4(0) {
}

extern "C" {

void FUN_00109554(char* self) {
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}

uint32_t FUN_00135ef4(char* self) {
    return *(uint32_t*)(self + 0) != 0;
}

uint32_t FUN_0015a78c(char* self) {
    return *(uint32_t*)(self + 4) != 0;
}

uint32_t FUN_0017c72c(char* self) {
    return *(uint32_t*)(self + 12) != 0;
}

void* FUN_0017de10(void* p) {
    char* self = (char*)p;

    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
    return p;
}

void FUN_001b5730(char* self) {
    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
}

void FUN_0020af54(char* self, uint32_t value) {
    char* p = *(char**)(self + 144);
    *(uint32_t*)(p + 64) = value;
}

uint32_t FUN_005d41dc(char* self) {
    return *(uint32_t*)(self + 8) != 0;
}

char* FUN_005d4880(char* self) {
    return self + 276;
}

void FUN_005d4ad4(char* self) {
    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
}

char* FUN_005d51fc(char* self) {
    return self + 292;
}

uint32_t FUN_005d5204(char* self) {
    return *(uint32_t*)(self + 276) != 0;
}

char* FUN_005db05c(char* self) {
    return self + 288;
}

uint32_t FUN_005db064(char* self) {
    return *(uint32_t*)(self + 276) != 0;
}

void FUN_005f23d8(char* self, uint32_t value) {
    char* p = *(char**)(self + 688);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f23e4(char* self, uint32_t value) {
    char* p = *(char**)(self + 696);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f23f0(char* self, uint32_t value) {
    char* p = *(char**)(self + 692);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f27bc(char* self, uint32_t value) {
    char* p = *(char**)(self + 700);
    *(uint32_t*)(p + 388) = value;
}

void FUN_00609d8c(char* self) {
    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
}

char* FUN_0060fb2c(char* self) {
    return self + 116;
}

uint32_t FUN_006106e4(char* self) {
    return *(uint32_t*)(self + 76) != 0;
}

char* FUN_006109ac(char* self) {
    return self + 4;
}

char* FUN_00610a78(char* self) {
    return self + 72;
}

char* FUN_00610a80(char* self) {
    return self + 132;
}

char* FUN_00610ad8(char* self) {
    return self + 72;
}

char* FUN_00610ae0(char* self) {
    return self + 132;
}
}
