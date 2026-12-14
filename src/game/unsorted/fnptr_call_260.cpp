/* armcc 5.04 b82 matched TU. */
/* Calls the function pointer at self+0x104 with self. No assert string names the file. */
#include "global.h"

extern "C" {

void FUN_00110268(char* self) {
    void (*fn)(char*) = *(void (**)(char*))(self + 260);
    fn(self);
}
}
