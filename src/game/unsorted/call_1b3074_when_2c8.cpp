/* armcc 5.04 b82 matched TU. */
/* FUN_001b676c (0x1B676C): calls FUN_001b3074 with 1 on the object at +0, when its word at +0x2C8 is set.
 * FUN_005ef494 (0x5EF494): calls FUN_001b3074 with 1 on the object at +0, when its word at +0x2C8 is set.
 * FUN_005ef920 (0x5EF920): calls FUN_001b3074 with 1 on the object at +0, when its word at +0x2C8 is set. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1B676CObj {
    /* 0x0 */ char unk_0[0x2C8];
    /* 0x2C8 */ void* model;
} Unk1B676CObj;

typedef struct Unk1B676C {
    /* 0x0 */ Unk1B676CObj* unk_0;
} Unk1B676C;

extern "C" {

void FUN_001b3074(void* model, s32 arg1); // 0x1B3074

void FUN_001b676c(Unk1B676C* self) {
    Unk1B676CObj* obj = self->unk_0;

    if (obj->model != NULL) {
        FUN_001b3074(obj, 1);
    }
}

void FUN_001b3074(void* model, s32 arg1); // 0x1B3074

void FUN_005ef494(Unk1B676C* self) {
    Unk1B676CObj* obj = self->unk_0;

    if (obj->model != NULL) {
        FUN_001b3074(obj, 1);
    }
}

void FUN_001b3074(void* model, s32 arg1); // 0x1B3074

void FUN_005ef920(Unk1B676C* self) {
    Unk1B676CObj* obj = self->unk_0;

    if (obj->model != NULL) {
        FUN_001b3074(obj, 1);
    }
}
}
