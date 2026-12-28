/* armcc 5.04 b82 matched TU. */
/* FUN_0044a32c (0x44A32C), FUN_00493d4c (0x493D4C) and FUN_005ef0f0 (0x5EF0F0), virtual tables' slots: pass their
 * second argument on to FUN_005ef134 (model_free_58.cpp) or, with 1, to FUN_005ef0fc (queue_model_58.cpp). Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_0044a32c(void* owner, struct Unk5EF134* self) {
    FUN_005ef134(self);
}

void FUN_00493d4c(void* owner, struct Unk5EF0FC* self) {
    FUN_005ef0fc(self, 1);
}

void FUN_005ef0f0(void* owner, struct Unk5EF0FC* self) {
    FUN_005ef0fc(self, 1);
}
}
