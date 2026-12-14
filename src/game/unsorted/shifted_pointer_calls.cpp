/* armcc 5.04 b82 matched TU. */
/* Calls with a shifted pointer and shifts the result back. No assert string names the file. */
#include "global.h"

extern "C" {

void* FUN_0014046c(void* p);
void* FUN_00166d30(void* p);
void* FUN_001d7400(void* p);
void* FUN_005c4e14(void* p);

char* FUN_00130cdc(char* self) {
    return (char*)FUN_0014046c(self + 0xC) - 0xC;
}

char* FUN_00196c44(char* self) {
    return (char*)FUN_001d7194(self + 0x10) - 0x10;
}

char* FUN_00196c58(char* self) {
    return (char*)FUN_001d7400(self + 0x10) - 0x10;
}

char* FUN_001b8998(char* self) {
    return (char*)FUN_001b8b28(self + 0x4) - 0x4;
}

char* FUN_005f8d7c(char* self) {
    return (char*)FUN_00166d30(self + 0x8) - 0x8;
}

char* FUN_005fb598(char* self) {
    return (char*)FUN_005c4e14(self + 0x8) - 0x8;
}
}
