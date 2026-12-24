/* armcc 5.04 b82 matched TU. */
/* FUN_00475924 (0x475924): frees the model and the draw list at D_0066C584. FUN_00475c24 (0x475C24): frees the
 * model and the draw list at D_0066C6BC. FUN_00476740 (0x476740): frees the model and the draw list at D_0066D440.
 * Written from the game's code. */
#include "global.h"

struct UnkListAndModel {
    void* list;
    void* model;
};

extern "C" {

extern UnkListAndModel D_0066C584;
extern UnkListAndModel D_0066C6BC;
extern UnkListAndModel D_0066D440;

void FUN_00475924(void) {
    if (D_0066C584.model != NULL) {
        FUN_001720e8(D_0066C584.model);
        FUN_001720e8(D_0066C584.model);
        FUN_001dace8(D_0072F7F0, D_0066C584.model);
        D_0066C584.model = NULL;
    }
    if (D_0066C584.list != NULL) {
        FUN_001c449c(D_0066C584.list);
        FUN_001c4514(D_0066C584.list);
        FUN_001dace8(D_0072F7F0, D_0066C584.list);
        D_0066C584.list = NULL;
    }
}

void FUN_00475c24(void) {
    if (D_0066C6BC.model != NULL) {
        FUN_001720e8(D_0066C6BC.model);
        FUN_001720e8(D_0066C6BC.model);
        FUN_001dace8(D_0072F7F0, D_0066C6BC.model);
        D_0066C6BC.model = NULL;
    }
    if (D_0066C6BC.list != NULL) {
        FUN_001c449c(D_0066C6BC.list);
        FUN_001c4514(D_0066C6BC.list);
        FUN_001dace8(D_0072F7F0, D_0066C6BC.list);
        D_0066C6BC.list = NULL;
    }
}

void FUN_00476740(void) {
    if (D_0066D440.model != NULL) {
        FUN_001720e8(D_0066D440.model);
        FUN_001720e8(D_0066D440.model);
        FUN_001dace8(D_0072F7F0, D_0066D440.model);
        D_0066D440.model = NULL;
    }
    if (D_0066D440.list != NULL) {
        FUN_001c449c(D_0066D440.list);
        FUN_001c4514(D_0066D440.list);
        FUN_001dace8(D_0072F7F0, D_0066D440.list);
        D_0066D440.list = NULL;
    }
}
}
