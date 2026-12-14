/* armcc 5.04 b82 matched TU. */
/* Passes an address and the caller's argument, swapped. No assert string names the file. */
#include "global.h"

extern "C" {

void FUN_00151f44(void* address, void* self);
void FUN_00162100(void* address, void* self);
void FUN_001cb900(void* address, void* self);
void FUN_001cb960(void* address, void* self);
void FUN_001d9860(void* address, void* self);

extern char D_007B2E14;
extern char D_007C16E0;
extern char D_007C1704;
extern char D_007C2D58;

void FUN_0013c774(void* self) {
    FUN_00162100(&D_007B2E14, self);
}

void FUN_0013d3f8(void* self) {
    FUN_00151f44(&D_007C1704, self);
}

void FUN_0013d408(void* self) {
    FUN_00151f50(&D_007C1704, self);
}

void FUN_00162268(void* self) {
    FUN_00162100(&D_007C16E0, self);
}

void FUN_001c1520(void* self) {
    FUN_001cb900(&D_007C1704, self);
}

void FUN_001c17e8(void* self) {
    FUN_001cb960(&D_007C1704, self);
}

void FUN_001d67c0(void* self) {
    FUN_001d9860(&D_007C2D58, self);
}
}
