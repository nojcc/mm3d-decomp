/* armcc 5.04 b82 matched TU. */
/* Calls a function with self and returns self. No assert string names the file. */
#include "global.h"

extern "C" {

void FUN_00155014(void* self);
void FUN_00165028(void* self);
void FUN_0017f85c(void* self);
void __aeabi_memcpy(void* dst, const void* src, size_t n); // 0x30009C

void* FUN_00130a2c(void* self) {
    FUN_00155014(self);
    return self;
}

void* FUN_001413f4(void* self) {
    FUN_00156b1c((char*)self);
    return self;
}

void* FUN_00154ff8(void* self) {
    FUN_00165028(self);
    return self;
}

void* FUN_00169b30(void* self) {
    FUN_0017f85c(self);
    return self;
}

void* FUN_00177c74(void* dst, const void* src, size_t n) {
    __aeabi_memcpy(dst, src, n);
    return dst;
}

void* FUN_005d4ae4(void* self) {
    FUN_005d4ad4((char*)self);
    return self;
}

void* FUN_005d508c(void* self) {
    FUN_001c2074(self);
    return self;
}
}
