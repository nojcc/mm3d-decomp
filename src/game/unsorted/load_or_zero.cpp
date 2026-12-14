/* armcc 5.04 b82 matched TU. */
/* Loads through a pointer, or returns 0. No assert string names the file. */
#include "global.h"

extern "C" {

uint32_t FUN_0018043c(char* self) {
    uint32_t* inner = *(uint32_t**)(self + 8);
    if (inner != NULL) {
        return *inner;
    }
    return 0;
}

uint32_t FUN_001998e0(char* self) {
    char* inner = *(char**)(self + 4);
    if (inner != NULL) {
        return *(uint16_t*)(inner + 0x20);
    }
    return 0;
}

uint32_t FUN_001998f0(char* self) {
    char* inner = *(char**)(self + 4);
    if (inner != NULL) {
        return *(uint16_t*)(inner + 0x22);
    }
    return 0;
}

uint32_t FUN_001bd8b8(char* self) {
    char* inner = *(char**)(self + 4);
    if (inner != NULL) {
        return *(uint16_t*)(inner + 0x26);
    }
    return 0;
}

uint32_t FUN_001bd8c8(char* self) {
    char* inner = *(char**)(self + 4);
    if (inner != NULL) {
        return *(uint16_t*)(inner + 0x28);
    }
    return 0;
}

uint32_t FUN_00610b80(char* self) {
    char* inner = *(char**)(self + 4);
    if (inner != NULL) {
        return *(uint16_t*)(inner + 0x24);
    }
    return 0;
}
}
