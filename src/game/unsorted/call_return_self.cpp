/* armcc 5.04 b82 matched TU. */
/* Calls a function with self and returns self; ~SeqPlayerHandle (0x130A2C) does as a destructor. No assert string names
 * the file. */
#include "global.h"

SeqPlayerHandle::~SeqPlayerHandle() {
    sound.FUN_00155014();
}

extern "C" {

void FUN_00165028(void* self);
void __aeabi_memcpy(void* dst, const void* src, size_t n); // 0x30009C

struct Unk156B1C* FUN_001413f4(struct Unk156B1C* self) {
    FUN_00156b1c(self);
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

// The destructor 0x61A918 registers for the object at 0x6A40B0.
struct Unk6A40B0* FUN_005d4ae4(struct Unk6A40B0* self) {
    FUN_005d4ad4(self);
    return self;
}

void* FUN_005d508c(void* self) {
    FUN_001c2074(self);
    return self;
}
}
