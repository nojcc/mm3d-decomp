/* armcc 5.04 b82 matched TU. */
/* Stores an address into the pointer a call returns. No assert string names the file. */
#include "global.h"

extern "C" {

extern char D_0063A8AC;
extern char D_0063B5E0;

void FUN_005c2b20(void) {
    void* result = FUN_005a1bfc();
    *(void**)result = &D_0063A8AC;
}

struct Unk63B5E0* FUN_005d8da4(void* block) {
    void* result = FUN_005d811c(block);
    *(void**)result = &D_0063B5E0;
    return (struct Unk63B5E0*)result;
}
}
