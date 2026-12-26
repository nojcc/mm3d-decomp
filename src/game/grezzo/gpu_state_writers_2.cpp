/* armcc 5.04 b82 matched TU. */
/* FUN_0016756c (0x16756C), FUN_001677d0 (0x1677D0) and FUN_005ecb30 (0x5ECB30): pick the writer of a PICA200 register
 * (gpu_state_writers_3.cpp). Each ends in a branch to the function after it, which armlink's --branchnop made a NOP;
 * they are a unit of their own, as armcc would inline those functions here. Written from the game's code: no zeldaret
 * counterpart. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

void FUN_0016756c(Unk140E10* self, bool arg1) {
    if (arg1) {
        FUN_00167a54(self);
    } else {
        FUN_00167580(self);
    }
}

void FUN_001677d0(Unk140E10* self, s32 arg1, s32 arg2, s32 arg3) {
    FUN_001677d4(self, arg1, arg2, arg3);
}

void FUN_005ecb30(Unk140E10* self, bool test, s32 func, bool write) {
    self->depthWrite = write;
    self->depthTest = test;
    if (test) {
        FUN_005ecab0(self, func, write, self->unk_D6);
    } else {
        FUN_005ecb6c(self, self->unk_D6);
    }
}
}
