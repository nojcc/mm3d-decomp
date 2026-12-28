/* armcc 5.04 b82 matched TU. */
/* FUN_0014169c (0x14169C): changes a model's resource, which counts its users. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063bbb4.h"

extern "C" {

void FUN_0014169c(Model* self, Unk63BBB4Resource* res) {
    if (self->res != NULL) {
        self->res->useCount--;
    }
    self->res = res;
    if (res != NULL) {
        res->useCount++;
    }
}
}
