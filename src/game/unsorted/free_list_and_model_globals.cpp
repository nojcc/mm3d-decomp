/* armcc 5.04 b82 matched TU. */
/* FUN_004765a8 (0x4765A8): frees the model and the draw list at D_0066D094. FUN_004768e4 (0x4768E4): frees the
 * model and the draw list at D_0066C0FC. FUN_0049a540 (0x49A540): frees the model and the draw list at D_0066D1D0.
 * FUN_0049a964 (0x49A964): frees the model and the draw list at D_0066E0BC. FUN_0049adec (0x49ADEC): frees the
 * model and the draw list at D_0066E218. FUN_004b51f8 (0x4B51F8): frees the model and the draw list at D_0066CA7C.
 * FUN_004b53a4 (0x4B53A4): frees the model and the draw list at D_0066CBB0. FUN_004d7960 (0x4D7960): frees the
 * model and the draw list at D_0066DAE4. FUN_004d7b0c (0x4D7B0C): frees the model and the draw list at D_0066DF74.
 * FUN_004f30d0 (0x4F30D0): frees the model and the draw list at D_0066BD5C. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004765a8(void) {
    if (D_0066D098 != NULL) {
        FUN_001720e8(D_0066D098);
        FUN_001720e8(D_0066D098);
        FUN_001dace8(D_0072F7F0, D_0066D098);
        D_0066D098 = NULL;
    }
    if (D_0066D094 != NULL) {
        FUN_001c449c(D_0066D094);
        FUN_001c4514(D_0066D094);
        FUN_001dace8(D_0072F7F0, D_0066D094);
        D_0066D094 = NULL;
    }
}

void FUN_004768e4(void) {
    if (D_0066C100 != NULL) {
        FUN_001720e8(D_0066C100);
        FUN_001720e8(D_0066C100);
        FUN_001dace8(D_0072F7F0, D_0066C100);
        D_0066C100 = NULL;
    }
    if (D_0066C0FC != NULL) {
        FUN_001c449c(D_0066C0FC);
        FUN_001c4514(D_0066C0FC);
        FUN_001dace8(D_0072F7F0, D_0066C0FC);
        D_0066C0FC = NULL;
    }
}

void FUN_0049a540(void) {
    if (D_0066D1D4 != NULL) {
        FUN_001720e8(D_0066D1D4);
        FUN_001720e8(D_0066D1D4);
        FUN_001dace8(D_0072F7F0, D_0066D1D4);
        D_0066D1D4 = NULL;
    }
    if (D_0066D1D0 != NULL) {
        FUN_001c449c(D_0066D1D0);
        FUN_001c4514(D_0066D1D0);
        FUN_001dace8(D_0072F7F0, D_0066D1D0);
        D_0066D1D0 = NULL;
    }
}

void FUN_0049a964(void) {
    if (D_0066E0C0 != NULL) {
        FUN_001720e8(D_0066E0C0);
        FUN_001720e8(D_0066E0C0);
        FUN_001dace8(D_0072F7F0, D_0066E0C0);
        D_0066E0C0 = NULL;
    }
    if (D_0066E0BC != NULL) {
        FUN_001c449c(D_0066E0BC);
        FUN_001c4514(D_0066E0BC);
        FUN_001dace8(D_0072F7F0, D_0066E0BC);
        D_0066E0BC = NULL;
    }
}

void FUN_0049adec(void) {
    if (D_0066E21C != NULL) {
        FUN_001720e8(D_0066E21C);
        FUN_001720e8(D_0066E21C);
        FUN_001dace8(D_0072F7F0, D_0066E21C);
        D_0066E21C = NULL;
    }
    if (D_0066E218 != NULL) {
        FUN_001c449c(D_0066E218);
        FUN_001c4514(D_0066E218);
        FUN_001dace8(D_0072F7F0, D_0066E218);
        D_0066E218 = NULL;
    }
}

void FUN_004b51f8(void) {
    if (D_0066CA80 != NULL) {
        FUN_001720e8(D_0066CA80);
        FUN_001720e8(D_0066CA80);
        FUN_001dace8(D_0072F7F0, D_0066CA80);
        D_0066CA80 = NULL;
    }
    if (D_0066CA7C != NULL) {
        FUN_001c449c(D_0066CA7C);
        FUN_001c4514(D_0066CA7C);
        FUN_001dace8(D_0072F7F0, D_0066CA7C);
        D_0066CA7C = NULL;
    }
}

void FUN_004b53a4(void) {
    if (D_0066CBB4 != NULL) {
        FUN_001720e8(D_0066CBB4);
        FUN_001720e8(D_0066CBB4);
        FUN_001dace8(D_0072F7F0, D_0066CBB4);
        D_0066CBB4 = NULL;
    }
    if (D_0066CBB0 != NULL) {
        FUN_001c449c(D_0066CBB0);
        FUN_001c4514(D_0066CBB0);
        FUN_001dace8(D_0072F7F0, D_0066CBB0);
        D_0066CBB0 = NULL;
    }
}

void FUN_004d7960(void) {
    if (D_0066DAE8 != NULL) {
        FUN_001720e8(D_0066DAE8);
        FUN_001720e8(D_0066DAE8);
        FUN_001dace8(D_0072F7F0, D_0066DAE8);
        D_0066DAE8 = NULL;
    }
    if (D_0066DAE4 != NULL) {
        FUN_001c449c(D_0066DAE4);
        FUN_001c4514(D_0066DAE4);
        FUN_001dace8(D_0072F7F0, D_0066DAE4);
        D_0066DAE4 = NULL;
    }
}

void FUN_004d7b0c(void) {
    if (D_0066DF78 != NULL) {
        FUN_001720e8(D_0066DF78);
        FUN_001720e8(D_0066DF78);
        FUN_001dace8(D_0072F7F0, D_0066DF78);
        D_0066DF78 = NULL;
    }
    if (D_0066DF74 != NULL) {
        FUN_001c449c(D_0066DF74);
        FUN_001c4514(D_0066DF74);
        FUN_001dace8(D_0072F7F0, D_0066DF74);
        D_0066DF74 = NULL;
    }
}

void FUN_004f30d0(void) {
    if (D_0066BD60 != NULL) {
        FUN_001720e8(D_0066BD60);
        FUN_001720e8(D_0066BD60);
        FUN_001dace8(D_0072F7F0, D_0066BD60);
        D_0066BD60 = NULL;
    }
    if (D_0066BD5C != NULL) {
        FUN_001c449c(D_0066BD5C);
        FUN_001c4514(D_0066BD5C);
        FUN_001dace8(D_0072F7F0, D_0066BD5C);
        D_0066BD5C = NULL;
    }
}
}
