/* armcc 5.04 b82 matched TU. */
/* Calls with a shifted pointer and shifts the result back; Unk196C44's constructor (0x196C44) and
 * destructor (0x196C58) do for their member at +0x10. No assert string names the file. */
#include "global.h"
#include "unk_17f1f4.h"

Unk196C44::Unk196C44() {
}

Unk196C44::~Unk196C44() {
}

extern "C" {

void* FUN_0014046c(void* p);
void* FUN_00166d30(void* p);
void* FUN_005c4e14(void* p);

char* FUN_00130cdc(char* self) {
    return (char*)FUN_0014046c(self + 0xC) - 0xC;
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
