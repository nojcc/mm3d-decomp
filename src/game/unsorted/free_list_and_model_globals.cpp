/* armcc 5.04 b82 matched TU. */
/* FUN_004765a8 (0x4765A8): frees the texture sampler and the draw list at D_0066D094. FUN_004768e4 (0x4768E4): frees
 * the texture sampler and the draw list at D_0066C0FC. FUN_0049a540 (0x49A540): frees the texture sampler and the draw
 * list at D_0066D1D0. FUN_0049a964 (0x49A964): frees the texture sampler and the draw list at D_0066E0BC. FUN_0049adec
 * (0x49ADEC): frees the texture sampler and the draw list at D_0066E218. FUN_004b51f8 (0x4B51F8): frees the texture
 * sampler and the draw list at D_0066CA7C. FUN_004b53a4 (0x4B53A4): frees the texture sampler and the draw list at
 * D_0066CBB0. FUN_004d7960 (0x4D7960): frees the texture sampler and the draw list at D_0066DAE4. FUN_004d7b0c
 * (0x4D7B0C): frees the texture sampler and the draw list at D_0066DF74. FUN_004f30d0 (0x4F30D0): frees the texture
 * sampler and the draw list at D_0066BD5C. Written from the game's code. */
#include "global.h"
#include "unk_79cec0.h"

extern "C" {

void FUN_004765a8(void) {
    if (D_0066D098[0] != NULL) {
        RemovedCall(D_0066D098[0]);
        RemovedCall(D_0066D098[0]);
        FUN_001dace8(D_0072F7F0, D_0066D098[0]);
        D_0066D098[0] = NULL;
    }
    if (D_0066D094[0] != NULL) {
        FUN_001c449c(D_0066D094[0]);
        FUN_001c4514(D_0066D094[0]);
        FUN_001dace8(D_0072F7F0, D_0066D094[0]);
        D_0066D094[0] = NULL;
    }
}

void FUN_004768e4(void) {
    if (D_0066C100[0] != NULL) {
        RemovedCall(D_0066C100[0]);
        RemovedCall(D_0066C100[0]);
        FUN_001dace8(D_0072F7F0, D_0066C100[0]);
        D_0066C100[0] = NULL;
    }
    if (D_0066C0FC[0] != NULL) {
        FUN_001c449c(D_0066C0FC[0]);
        FUN_001c4514(D_0066C0FC[0]);
        FUN_001dace8(D_0072F7F0, D_0066C0FC[0]);
        D_0066C0FC[0] = NULL;
    }
}

void FUN_0049a540(void) {
    if (D_0066D1D4[0] != NULL) {
        RemovedCall(D_0066D1D4[0]);
        RemovedCall(D_0066D1D4[0]);
        FUN_001dace8(D_0072F7F0, D_0066D1D4[0]);
        D_0066D1D4[0] = NULL;
    }
    if (D_0066D1D0[0] != NULL) {
        FUN_001c449c(D_0066D1D0[0]);
        FUN_001c4514(D_0066D1D0[0]);
        FUN_001dace8(D_0072F7F0, D_0066D1D0[0]);
        D_0066D1D0[0] = NULL;
    }
}

void FUN_0049a964(void) {
    if (D_0066E0C0[0] != NULL) {
        RemovedCall(D_0066E0C0[0]);
        RemovedCall(D_0066E0C0[0]);
        FUN_001dace8(D_0072F7F0, D_0066E0C0[0]);
        D_0066E0C0[0] = NULL;
    }
    if (D_0066E0BC[0] != NULL) {
        FUN_001c449c(D_0066E0BC[0]);
        FUN_001c4514(D_0066E0BC[0]);
        FUN_001dace8(D_0072F7F0, D_0066E0BC[0]);
        D_0066E0BC[0] = NULL;
    }
}

void FUN_0049adec(void) {
    if (D_0066E21C[0] != NULL) {
        RemovedCall(D_0066E21C[0]);
        RemovedCall(D_0066E21C[0]);
        FUN_001dace8(D_0072F7F0, D_0066E21C[0]);
        D_0066E21C[0] = NULL;
    }
    if (D_0066E218[0] != NULL) {
        FUN_001c449c(D_0066E218[0]);
        FUN_001c4514(D_0066E218[0]);
        FUN_001dace8(D_0072F7F0, D_0066E218[0]);
        D_0066E218[0] = NULL;
    }
}

void FUN_004b51f8(void) {
    if (D_0066CA80[0] != NULL) {
        RemovedCall(D_0066CA80[0]);
        RemovedCall(D_0066CA80[0]);
        FUN_001dace8(D_0072F7F0, D_0066CA80[0]);
        D_0066CA80[0] = NULL;
    }
    if (D_0066CA7C[0] != NULL) {
        FUN_001c449c(D_0066CA7C[0]);
        FUN_001c4514(D_0066CA7C[0]);
        FUN_001dace8(D_0072F7F0, D_0066CA7C[0]);
        D_0066CA7C[0] = NULL;
    }
}

void FUN_004b53a4(void) {
    if (D_0066CBB4[0] != NULL) {
        RemovedCall(D_0066CBB4[0]);
        RemovedCall(D_0066CBB4[0]);
        FUN_001dace8(D_0072F7F0, D_0066CBB4[0]);
        D_0066CBB4[0] = NULL;
    }
    if (D_0066CBB0[0] != NULL) {
        FUN_001c449c(D_0066CBB0[0]);
        FUN_001c4514(D_0066CBB0[0]);
        FUN_001dace8(D_0072F7F0, D_0066CBB0[0]);
        D_0066CBB0[0] = NULL;
    }
}

void FUN_004d7960(void) {
    if (D_0066DAE8[0] != NULL) {
        RemovedCall(D_0066DAE8[0]);
        RemovedCall(D_0066DAE8[0]);
        FUN_001dace8(D_0072F7F0, D_0066DAE8[0]);
        D_0066DAE8[0] = NULL;
    }
    if (D_0066DAE4[0] != NULL) {
        FUN_001c449c(D_0066DAE4[0]);
        FUN_001c4514(D_0066DAE4[0]);
        FUN_001dace8(D_0072F7F0, D_0066DAE4[0]);
        D_0066DAE4[0] = NULL;
    }
}

void FUN_004d7b0c(void) {
    if (D_0066DF78[0] != NULL) {
        RemovedCall(D_0066DF78[0]);
        RemovedCall(D_0066DF78[0]);
        FUN_001dace8(D_0072F7F0, D_0066DF78[0]);
        D_0066DF78[0] = NULL;
    }
    if (D_0066DF74[0] != NULL) {
        FUN_001c449c(D_0066DF74[0]);
        FUN_001c4514(D_0066DF74[0]);
        FUN_001dace8(D_0072F7F0, D_0066DF74[0]);
        D_0066DF74[0] = NULL;
    }
}

void FUN_004f30d0(void) {
    if (D_0066BD60[0] != NULL) {
        RemovedCall(D_0066BD60[0]);
        RemovedCall(D_0066BD60[0]);
        FUN_001dace8(D_0072F7F0, D_0066BD60[0]);
        D_0066BD60[0] = NULL;
    }
    if (D_0066BD5C[0] != NULL) {
        FUN_001c449c(D_0066BD5C[0]);
        FUN_001c4514(D_0066BD5C[0]);
        FUN_001dace8(D_0072F7F0, D_0066BD5C[0]);
        D_0066BD5C[0] = NULL;
    }
}
}
