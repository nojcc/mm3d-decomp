/* armcc 5.04 b82 matched TU. */
/* FUN_00112e9c (0x112E9C): while the entry is being read, hands each file that has arrived to FUN_0012cce0 and frees
 * its request. FUN_00112f58 calls it for each entry. Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/unk_112f58.h"

extern "C" {

void FUN_00112e9c(Unk112F58Entry* self) {
    if (self->state == 1) {
        if (self->request != NULL && FUN_001cdb04(self->request)) {
            FUN_0012cce0(self, self->request->GetData(), self->request->GetSize(), 0);
            FUN_001de154(self->request);
            self->request = NULL;
        }
        if (self->request2 != NULL && FUN_001cdb04(self->request2)) {
            FUN_0012cce0(self, self->request2->GetData(), self->request2->GetSize(), 1);
            FUN_001de154(self->request2);
            self->request2 = NULL;
        }
    }
}
}
